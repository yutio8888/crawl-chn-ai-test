# Build and Deployment Workflow

Dedicated detached worktrees isolate target-specific object files. Persistent
ccache profiles improve rebuilds without allowing arbitrary development
worktrees to mutate shared caches.

## Targets

| Worktree | Target | Helper |
|---|---|---|
| Main repository | WSL console | `crawl-ref/source/util/build-console.sh` |
| Main repository (macOS) | macOS Tiles DMG | `make TILES=y mac-app-tiles-dmg -j4` |
| `.worktrees/linux-console` | Linux Console PR build | `.claude/scripts/local_build.py run --target linux` |
| `.worktrees/mingw-tiles` | Windows tiles | `crawl-ref/source/util/build-tiles.sh` |
| `.worktrees/android-tiles` | Android APK | `crawl-ref/source/util/build-android.sh` |

Formal version tags, closed-world artifact validation, checksums, draft
Releases, and the manual publication gate are defined in
[release-workflow.md](release-workflow.md).

Routine pull requests, scheduled runs, and manual branch runs
execute tooling and static CI gates on Ubuntu and compile Android, Linux, and
Windows, with same-repository PR builds eligible for the local reuse described
below. Remote Android debug APKs remain available for device testing; Windows builds
compile Tiles without creating or uploading a release ZIP. Release tags matching
the workflow's stable or trunk tag rules additionally run the macOS tooling and
static gates, build the macOS DMG, and package and upload Windows Tiles. Tagged
draft Releases retain full runtime checks, Android signing, and closed-world
validation of the Windows ZIP, macOS DMG, and Android release APK.

Use at most eight parallel build jobs. Agents compiling while other work is in
progress should use four jobs and avoid concurrent compile storms.

## Console

From the main worktree:

```bash
cd crawl-ref/source
bash util/build-console.sh
```

The helper configures the console ccache profile and builds the `crawl` binary.

Stable releases use `make -j4 package-linux-console` on Ubuntu 22.04 x86_64.
The ZIP contains `stone_soup-console-X.Y/` with the executable, data and settings,
plus `README-linux.txt` listing runtime dependencies. The workflow unpacks the
versioned ZIP, runs `./crawl -version`, and checks `ldd` for missing libraries.
The Windows Console release ZIP uses
`make -j4 CROSSHOST=x86_64-w64-mingw32 package-windows-console`. Pull requests
to a stable base branch also run this packaging target to verify the Windows
console build.

## macOS Tiles DMG

From the main worktree on macOS:

```bash
cd crawl-ref/source
make TILES=y mac-app-tiles-dmg -j4
```

The build produces an ad-hoc-signed Apple application DMG under
`mac-app-zips/`. The signature seals the final assembled bundle so macOS can
launch it, but it is not an Apple Developer signature and does not provide
notarization.
GitHub Actions fully validates the versioned DMG on the macOS runner
(`verify_release_artifacts.py --dmg-only`), uploads it as the `macos-tiles-app`
artifact together with its SHA-256 verification evidence
(`macos-tiles-dmg-evidence`), and includes it in tagged draft Releases after the
Linux release job's closed-world artifact validation matches the downloaded DMG
to that evidence.
Because this release profile has no Apple Developer signing or notarization,
macOS Gatekeeper may require the user to choose “Open” from the app's
Control-click menu or “Open Anyway” in System Settings → Privacy & Security.
The release notes must also provide the SHA-256 check and the quarantine-removal
command for users who need the explicit command-line override.

## Local PR build preflight

Linux Console, Windows Tiles and Android PR builds can run locally before a push. Install the
dependencies from the matching job in [ci.yml](../.github/workflows/ci.yml),
including its Java, Gradle, Android SDK and NDK versions. Set `JAVA_HOME` and
`ANDROID_SDK_ROOT` for that installation and put the matching tools on `PATH`.
The local runner reads the workflow's build commands and tool versions; it
does not maintain a second version list.

From a clean committed checkout with initialized submodules:

```bash
python3 .claude/scripts/local_build.py run --target all
# Or select --target linux / --target windows / --target android.
```

The runner isolates each heavy build step through `run_isolated.sh` and reuses
the dedicated detached build worktrees and caches. It refuses
dirty or mismatched sources/submodules, locks the selected build worktrees,
limits build concurrency, and checks the source state again after building.
Logs remain under the existing `.claude/metrics/verify/` directory. Android's
PR profile includes project preparation, launcher unit tests and the arm64
`buildTest` APK; it does not establish four-ABI or release-signing coverage.

For an authorized push, add `--push --publish`. Only after all selected builds
succeed does the runner push the current branch and publish GitHub commit
statuses `local-build/linux-console`, `local-build/windows-tiles` and/or
`local-build/android-buildtest` for
the exact tested SHA. For a new PR, run this before creating the PR. Existing
PRs allow a short lookup window after a push; if publication arrives too late,
the ordinary remote build still runs. Publishing requires a GitHub credential
with permission to write commit statuses in the origin repository.

CI reuses each platform independently, only for same-repository PRs whose
current base is an ancestor of the tested head. A newer failed/pending status,
missing or mismatched evidence, a fork, diverged base or lookup failure retains
the normal build. Tags, schedules and manual workflows still build remotely.
Other checks remain required. A locally reused Android build has its APK in
the local build worktree; the skipped remote job does not upload an artifact.

## Windows Tiles

Create the dedicated detached worktree once from the main repository root:

```bash
git worktree add .worktrees/mingw-tiles --detach HEAD
git -C .worktrees/mingw-tiles submodule update --init --recursive
```

The submodule initialization is required before the first build. A newly
created worktree contains empty contrib submodule directories; without this
step, the MinGW build stops when a required contrib Makefile is missing. The
initialized submodules and their target-specific build products remain in the
persistent build worktree for later incremental deployments.

Then build from the main worktree:

```bash
cd crawl-ref/source
bash util/build-tiles.sh
```

The helper refuses a dirty caller or `.worktrees/mingw-tiles`, synchronizes the
detached worktree to the calling checkout's exact HEAD, and runs the MinGW build.

GitHub Actions builds the distributable archive with
`make CROSSHOST=x86_64-w64-mingw32 package-windows-tiles -j4` and uploads the
versioned ZIP as the `windows-tiles` artifact. The package contains the binary,
runtime data, settings directory, documentation, and versioned Maple font.

Manual synchronization is discouraged. If diagnosis requires it, reproduce the
same guard exactly:

```bash
REPO_ROOT="$(git rev-parse --show-toplevel)"
MAIN_HEAD="$(git -C "$REPO_ROOT" rev-parse HEAD)"
cd "$REPO_ROOT/.worktrees/mingw-tiles"
test -z "$(git status --porcelain --untracked-files=all)" || {
  echo "refusing destructive sync: build worktree is dirty" >&2
  exit 1
}
git reset --hard "$MAIN_HEAD"
cd crawl-ref/source
make CROSSHOST=x86_64-w64-mingw32 TILES=y -j8
```

This exception applies only to the dedicated detached build worktree. Never use
the reset pattern in the main checkout or a development worktree.

## Android

The Android helper requires the Android SDK and NDK described by
`crawl-ref/docs/develop/android.txt`.

```bash
cd crawl-ref/source
bash util/build-android.sh            # buildTest, arm64-v8a
bash util/build-android.sh --release  # release/all configured ABIs
```

Release builds require the signing environment validated by the helper. The
helper refuses success if the resulting APK remains unsigned. Do not document
or deploy an `*-unsigned.apk` as a successful artifact.

GitHub Actions keeps the four-ABI debug APK from scheduled
and manual runs as the `android-debug-apk` test artifact. It replaces Gradle's
ephemeral debug signature with a dedicated stable test certificate, verifies
the pinned public certificate digest, and only then uploads the APK. This lets
testers install later branch artifacts as updates without exposing or reusing
the production release key. Pull requests cannot access the test signing
secrets; their arm64 `buildTest` APK uses Gradle's ephemeral debug signature and is
named `android-pr-debug-apk` so it cannot
be mistaken for the update channel.

Release tags skip the four-ABI Debug build, its test-signing secrets, and the
`android-debug-apk` upload. They retain launcher unit tests. The workflow builds
`assembleRelease`, zipaligns and signs the APK, verifies the signature and four-ABI PCRE contract,
and uploads the versioned file as `android-release-apk`:

```text
stone_soup-X.Y.Z-zhA-B-CCC-android.apk
```

Android's Gradle dependency cache does not cache native C++ objects. The host
Makefile's ccache configuration also does not automatically wrap Gradle's
`ndkBuild`. A future native cache must distinguish ABI, NDK/compiler, build
variant and compiler options, verify invalidation when inputs change, and
compare cold and warm builds on the same runner class. Signing material must
remain outside that cache.

Configure dedicated test-signing Actions secrets
`ANDROID_TEST_KEYSTORE_BASE64`, `ANDROID_TEST_KEYSTORE_PASS`, and
`ANDROID_TEST_KEY_ALIAS`. The test key password is also used as its private-key
password. Configure the separate production secrets `ANDROID_KEYSTORE_BASE64`,
`ANDROID_KEYSTORE_PASS`, and `ANDROID_KEY_ALIAS`; `ANDROID_KEY_PASS` is optional
and falls back to the production store password. The workflow passes passwords
to `apksigner` through environment-variable references, never as literal
command-line values. The Android `versionCode` comes from the positive,
monotonically increasing `GITHUB_RUN_NUMBER`; the player-visible `versionName`
remains the release tag. Missing required secrets, invalid Base64, an empty
decoded keystore, a wrong password or alias, or a test certificate that differs
from the pinned digest fails before its artifact is uploaded. An unsigned or
unverifiable APK is never uploaded as a test or release asset.

## Windows Deployment

### Deployment path configuration

The deployment root can be configured once for a different mount or artifact
location:

```bash
cp .dcss-paths.conf.example .dcss-paths.conf
# Edit DCSS_DEPLOY_ROOT in the ignored local copy.
```

The local file is a non-executable `key=value` format. It accepts only
`DCSS_DEPLOY_ROOT`, `DCSS_WINDOWS_DEPLOY_DIR`, and
`DCSS_ANDROID_DEPLOY_DIR`; relative values are anchored at the repository root.
Set `DCSS_PATH_CONFIG` to use a different config file. An explicitly selected
but missing file is an error.

Resolution precedence is command-line target, matching per-target environment
variable, `DCSS_DEPLOY_ROOT`, then `.artifacts`. Existing environment variables
override the local config file. The shared root produces `windows-tiles/` and
`android/` subdirectories unless a per-target destination is configured.

Use the guarded deployment helper from the repository root:

```bash
bash .claude/scripts/deploy.sh
DCSS_WINDOWS_DEPLOY_DIR=../crawl-game bash .claude/scripts/deploy.sh
```

It first requires the versioned Maple font, then synchronizes and builds the
MinGW worktree, copies `crawl.exe`, `dat/`, the exact font, and any non-empty
local `init.txt` override, verifies the deployed copies, and clears the target
`saves/db/` cache so TextDB changes are reloaded. It fails before building when
the required font is absent or invalid. Close the running game before
deployment.

Without a path configuration, deployment goes to the ignored
repository-relative `.artifacts/windows-tiles/` directory. Relative values are
resolved from the repository root before the script enters a build worktree;
absolute values remain accepted when an external destination is required.

The Chinese language, Maple font roles, and local Tiles window geometry are C++
defaults. A non-empty local `crawl-ref/source/init.txt` is copied unchanged as
an optional user override; when it is empty or absent, deployment removes any
stale target `init.txt` so it cannot override the compiled defaults.

## Android Deployment

```bash
bash .claude/scripts/deploy-android.sh
DCSS_ANDROID_DEPLOY_DIR=../crawl-apks \
  bash .claude/scripts/deploy-android.sh --release
```

The deployment helper invokes the Android build helper and refuses to copy an
unsigned APK. Its default destination is the ignored repository-relative
`.artifacts/android/` directory; relative overrides are resolved from the
repository root.

## WebTiles Deployment

The binary picks item, monster and terrain tiles by number; the browser maps
those numbers through `tileinfo-*.js` onto the PNG atlases. All three must come
from the same build. Upstream syncs regularly insert new tiles (for example a
new unrand tile early in `main.png`), so a binary paired with an older
`main.png`/`tileinfo-main.js` shows the neighbouring tile for almost every item.

1. Build once, in a clean or dedicated tree: `make WEBTILES=y -j4` from
   `crawl-ref/source`. This regenerates rltiles and copies the PNGs,
   `tileinfo-*.js` and `status-icon-sizes.js` into `webserver/game_data/static`.
   A first parallel run can stop on `status-icon-sizes.js`; re-running `make`
   completes it.
2. Deploy `crawl` and `webserver/game_data/` from that same build. The game's
   `client_path` in `games.d/*.yaml` must point at that `game_data` directory
   (or install with `WEBDIR=...` and use the matching path), not at a copy from
   an earlier build.
3. Restart the WebTiles server after deploying, then start a new game.

The server derives the `/gamedata/<hash>/` URL from `client_path`, the reported
binary version and a fingerprint of the static files, so rebuilt atlases get a
fresh URL and browsers do not pair a new binary with cached tiles. Clearing the
browser cache is not a substitute for redeploying matching files.

## Local `init.txt` and Fonts

`crawl-ref/source/init.txt` remains intentionally gitignored and is needed only
for user overrides. This localization repository does not modify or extend the
upstream `crawl-ref/source/contrib/fonts` submodule. Instead, the OFL-licensed
`MapleMono-NF-CN-Regular.ttf` is versioned directly under
`crawl-ref/source/dat/tiles/`, so normal builds and CI packages contain it.

The configured Maple font is CJK-capable and is the default primary font for
all tile text roles. Renderer fallback support remains available for other
configurations; see `docs/cjk-tiles-architecture.md`. Do not change the font
submodule pointer. Font licensing references are listed in the root `README.md`.

## ccache

Persistent caches live in the ignored root `.ccache/` directory:

| Profile | Directory |
|---|---|
| Console | `.ccache/console` |
| WebTiles | `.ccache/webtiles` |
| Native tiles | `.ccache/native-tiles` |
| Windows tiles | `.ccache/mingw-tiles` |
| Android host preparation | `.ccache/android-tiles/<variant>/host` |
| Android NDK | `.ccache/android-tiles/<variant>/ndk` |

Android variants use separate directories. ABI, compiler and compiler-option
differences remain part of ccache's normal content key; caches are not recreated
per commit. Gradle/NDK also retain their existing per-variant/ABI outputs.

Only the main worktree and the dedicated build worktrees write their
matching cache. Other worktrees use it read-only with statistics disabled and
temporary files outside the persistent cache.

Inspect the selected policy with:

```bash
cd crawl-ref/source
make ccache-config
make CROSSHOST=x86_64-w64-mingw32 ccache-config
make ANDROID=1 ccache-config
```

Contrib libraries remain isolated by toolchain under
`contrib/install/$(ARCH)/`.

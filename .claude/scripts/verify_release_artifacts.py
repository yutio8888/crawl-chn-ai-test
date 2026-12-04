#!/usr/bin/env python3
"""Fail-closed validation for the DCSS Chinese release artifacts."""

from __future__ import annotations

import argparse
import hashlib
import os
import re
import stat
import subprocess
import tempfile
import zipfile
from dataclasses import dataclass, replace
from pathlib import Path, PurePosixPath


RELEASE_TAG_RE = re.compile(
    r"(?:[0-9]+\.[0-9]+\.[0-9]+-zh[1-9][0-9]*-[1-9][0-9]*|[0-9]+\.[0-9]+-trunk)-"
    r"(?:00[1-9]|0[1-9][0-9]|[1-9][0-9]{2})\Z"
)
COMMIT_RE = re.compile(r"[0-9a-f]{40}\Z")
ZH_DATA_TREES = (
    "crawl-ref/source/dat/i18n/zh",
    "crawl-ref/source/dat/database/zh",
    "crawl-ref/source/dat/descript/zh",
)
ANDROID_ABIS = ("arm64-v8a", "armeabi-v7a", "x86", "x86_64")
ANDROID_LIBRARIES = ("libmain.so", "libpcre.so")
DMG_EVIDENCE_HEADER = "DCSS macOS DMG verification evidence v1"
DMG_EVIDENCE_CHECKS = (
    "hdiutil attach -readonly; closed mounted tree; ZH data trees; "
    "content sources; codesign --verify --deep --strict; "
    "codesign --display Signature=adhoc"
)
DMG_EVIDENCE_RE = re.compile(
    re.escape(DMG_EVIDENCE_HEADER) + "\n"
    "Release tag: (?P<tag>[^\r\n]*)\n"
    "Commit: (?P<commit>[^\r\n]*)\n"
    "File: (?P<file>[^\r\n]*)\n"
    "SHA-256: (?P<sha256>[^\r\n]*)\n"
    "Verified: " + re.escape(DMG_EVIDENCE_CHECKS) + r"\n\Z"
)


class ReleaseArtifactError(RuntimeError):
    """Raised when a release archive violates the closed-world contract."""


@dataclass(frozen=True)
class ContentSource:
    member: str
    source: str
    normalize_crlf: bool = False


@dataclass(frozen=True)
class ArtifactRule:
    filename: str
    archive_type: str
    root: str | None
    required_files: tuple[str, ...]
    executable_files: tuple[str, ...]
    content_sources: tuple[ContentSource, ...]
    data_root: str
    normalize_text_crlf: bool


def artifact_rules(tag: str) -> tuple[ArtifactRule, ...]:
    major = ".".join(tag.split("-", 1)[0].split(".")[:2])
    windows_root = f"stone_soup-tiles-{major}"
    macos_name = "Dungeon Crawl Stone Soup"
    if "-trunk-" in tag:
        macos_name += " Trunk"
    macos_name += " - Tiles"
    macos_root = f"{macos_name}.app"
    macos_resources = f"{macos_root}/Contents/Resources"
    macos_executable = (
        f"{macos_root}/Contents/MacOS/{macos_name}"
    )
    platforms = (
        ArtifactRule(
            filename=f"stone_soup-{tag}-tiles-win32.zip",
            archive_type="zip",
            root=windows_root,
            required_files=(
                f"{windows_root}/crawl.exe",
                f"{windows_root}/dat/i18n/zh/source.txt",
                f"{windows_root}/dat/tiles/MapleMono-NF-CN-Regular.ttf",
                f"{windows_root}/docs/license/LICENSE-Maple-Mono.txt",
                f"{windows_root}/settings/init.txt",
                f"{windows_root}/LICENSE",
            ),
            executable_files=(),
            content_sources=(
                ContentSource(
                    f"{windows_root}/dat/i18n/zh/source.txt",
                    "crawl-ref/source/dat/i18n/zh/source.txt",
                    normalize_crlf=True,
                ),
                ContentSource(
                    f"{windows_root}/dat/tiles/MapleMono-NF-CN-Regular.ttf",
                    "crawl-ref/source/dat/tiles/MapleMono-NF-CN-Regular.ttf",
                ),
                ContentSource(
                    f"{windows_root}/docs/license/LICENSE-Maple-Mono.txt",
                    "docs/fonts/LICENSE-Maple-Mono.txt",
                ),
                ContentSource(
                    f"{windows_root}/settings/init.txt",
                    "crawl-ref/settings/init.txt",
                    normalize_crlf=True,
                ),
                ContentSource(f"{windows_root}/LICENSE", "LICENSE"),
            ),
            data_root=f"{windows_root}/dat",
            normalize_text_crlf=True,
        ),
        ArtifactRule(
            filename=f"stone_soup-{tag}-tiles-macosx.dmg",
            archive_type="dmg",
            root=macos_root,
            required_files=(
                macos_executable,
                f"{macos_root}/Contents/Info.plist",
                f"{macos_resources}/dat/i18n/zh/source.txt",
                f"{macos_resources}/dat/tiles/MapleMono-NF-CN-Regular.ttf",
                f"{macos_resources}/docs/license/LICENSE-Maple-Mono.txt",
                f"{macos_resources}/settings/init.txt",
                f"{macos_resources}/LICENSE.txt",
            ),
            executable_files=(macos_executable,),
            content_sources=(
                ContentSource(
                    f"{macos_resources}/dat/i18n/zh/source.txt",
                    "crawl-ref/source/dat/i18n/zh/source.txt",
                ),
                ContentSource(
                    f"{macos_resources}/dat/tiles/MapleMono-NF-CN-Regular.ttf",
                    "crawl-ref/source/dat/tiles/MapleMono-NF-CN-Regular.ttf",
                ),
                ContentSource(
                    f"{macos_resources}/docs/license/LICENSE-Maple-Mono.txt",
                    "docs/fonts/LICENSE-Maple-Mono.txt",
                ),
                ContentSource(
                    f"{macos_resources}/settings/init.txt",
                    "crawl-ref/settings/init.txt",
                ),
                ContentSource(f"{macos_resources}/LICENSE.txt", "LICENSE"),
            ),
            data_root=f"{macos_resources}/dat",
            normalize_text_crlf=False,
        ),
        ArtifactRule(
            filename=f"stone_soup-{tag}-android.apk",
            archive_type="apk",
            root=None,
            required_files=(
                "AndroidManifest.xml",
                *(
                    f"lib/{abi}/{library}"
                    for abi in ANDROID_ABIS
                    for library in ANDROID_LIBRARIES
                ),
            ),
            executable_files=(),
            content_sources=(),
            data_root="assets/dat",
            normalize_text_crlf=False,
        ),
    )
    if "-trunk-" in tag:
        return platforms

    console_root = f"stone_soup-console-{major}"
    return (
        *platforms,
        ArtifactRule(
            filename=f"stone_soup-{tag}-console-win32.zip",
            archive_type="zip",
            root=console_root,
            required_files=(
                f"{console_root}/crawl.exe",
                f"{console_root}/settings/init.txt",
                f"{console_root}/LICENSE",
            ),
            executable_files=(),
            content_sources=(
                ContentSource(
                    f"{console_root}/settings/init.txt",
                    "crawl-ref/settings/init.txt",
                    normalize_crlf=True,
                ),
                ContentSource(f"{console_root}/LICENSE", "LICENSE"),
            ),
            data_root=f"{console_root}/dat",
            normalize_text_crlf=True,
        ),
        ArtifactRule(
            filename=f"stone_soup-{tag}-console-linux-x86_64.zip",
            archive_type="zip",
            root=console_root,
            required_files=(
                f"{console_root}/crawl",
                f"{console_root}/settings/init.txt",
                f"{console_root}/README-linux.txt",
                f"{console_root}/LICENSE",
            ),
            executable_files=(f"{console_root}/crawl",),
            content_sources=(
                ContentSource(f"{console_root}/settings/init.txt", "crawl-ref/settings/init.txt"),
                ContentSource(
                    f"{console_root}/README-linux.txt",
                    "crawl-ref/source/util/linux-console-README.txt",
                ),
                ContentSource(f"{console_root}/LICENSE", "LICENSE"),
            ),
            data_root=f"{console_root}/dat",
            normalize_text_crlf=False,
        ),
    )


def release_rules(tag: str, source_root: Path) -> tuple[ArtifactRule, ...]:
    data_source_root = source_root / "crawl-ref/source/dat"
    tree_files: list[Path] = []
    for relative_tree in ZH_DATA_TREES:
        tree = source_root / relative_tree
        if tree.is_symlink() or not tree.is_dir():
            raise ReleaseArtifactError(
                f"required ZH data tree is missing or unsafe: {relative_tree!r}"
            )
        files: list[Path] = []
        for entry in tree.rglob("*"):
            if entry.is_symlink():
                raise ReleaseArtifactError(
                    f"symbolic link in required ZH data tree: "
                    f"{entry.relative_to(source_root).as_posix()!r}"
                )
            if entry.is_dir():
                continue
            if not entry.is_file():
                raise ReleaseArtifactError(
                    f"special entry in required ZH data tree: "
                    f"{entry.relative_to(source_root).as_posix()!r}"
                )
            files.append(entry)
        if not files:
            raise ReleaseArtifactError(
                f"required ZH data tree is empty: {relative_tree!r}"
            )
        tree_files.extend(sorted(files))

    expanded: list[ArtifactRule] = []
    for rule in artifact_rules(tag):
        sources = {contract.member: contract for contract in rule.content_sources}
        required = list(rule.required_files)
        for source in tree_files:
            data_relative = source.relative_to(data_source_root).as_posix()
            member = f"{rule.data_root}/{data_relative}"
            contract = ContentSource(
                member,
                source.relative_to(source_root).as_posix(),
                normalize_crlf=(
                    rule.normalize_text_crlf
                    and source.suffix.lower() in (".txt", ".des")
                ),
            )
            existing = sources.get(member)
            if existing is not None and existing != contract:
                raise ReleaseArtifactError(
                    f"conflicting content contract for archive member {member!r}"
                )
            sources[member] = contract
            if member not in required:
                required.append(member)
        expanded.append(
            replace(
                rule,
                required_files=tuple(required),
                content_sources=tuple(sources.values()),
            )
        )
    return tuple(expanded)


def _validate_member_names(
    names: list[str], *, root: str | None, archive_name: str,
    apk_resource_files: set[str] | None = None,
) -> None:
    seen: set[str] = set()
    seen_casefolded: dict[str, str] = {}
    root_prefix = f"{root}/" if root is not None else None
    for name in names:
        if not name or "\\" in name or "//" in name:
            raise ReleaseArtifactError(
                f"{archive_name}: invalid archive member path {name!r}"
            )
        canonical = name.rstrip("/")
        raw_parts = canonical.split("/")
        path = PurePosixPath(canonical)
        if (
            path.is_absolute()
            or any(part in ("", ".", "..") for part in raw_parts)
        ):
            raise ReleaseArtifactError(
                f"{archive_name}: unsafe archive member path {name!r}"
            )
        if canonical in seen:
            raise ReleaseArtifactError(
                f"{archive_name}: duplicate archive member {canonical!r}"
            )
        folded = canonical.casefold()
        if folded in seen_casefolded:
            previous = seen_casefolded[folded]
            # AAPT2 resource-path shortening uses both upper- and lower-case
            # names. Android reads these files by exact path from resources.arsc;
            # they are not extracted onto the host's case-insensitive filesystem.
            resource_variants = (
                apk_resource_files is not None
                and previous in apk_resource_files
                and name in apk_resource_files
            )
            if not resource_variants:
                raise ReleaseArtifactError(
                    f"{archive_name}: case-insensitive member collision {canonical!r}"
                )
        seen.add(canonical)
        seen_casefolded[folded] = name
        if (
            root is not None
            and canonical != root
            and not canonical.startswith(root_prefix)
        ):
            raise ReleaseArtifactError(
                f"{archive_name}: member outside expected root {root!r}: "
                f"{canonical!r}"
            )


def _validate_zh_member_set(
    archive_name: str,
    members: list[tuple[str, bool]],
    rule: ArtifactRule,
) -> None:
    expected_files = {
        contract.member
        for contract in rule.content_sources
        if any(
            contract.source.startswith(f"{tree}/")
            for tree in ZH_DATA_TREES
        )
    }
    prefixes = tuple(
        f"{rule.data_root}/"
        f"{Path(tree).relative_to('crawl-ref/source/dat').as_posix()}"
        for tree in ZH_DATA_TREES
    )
    expected_directories: set[str] = set()
    for filename in expected_files:
        parent = PurePosixPath(filename).parent
        while any(
            str(parent) == prefix or str(parent).startswith(f"{prefix}/")
            for prefix in prefixes
        ):
            expected_directories.add(str(parent))
            parent = parent.parent

    for name, is_directory in members:
        canonical = name.rstrip("/")
        if not any(
            canonical == prefix or canonical.startswith(f"{prefix}/")
            for prefix in prefixes
        ):
            continue
        expected = expected_directories if is_directory else expected_files
        if canonical not in expected:
            kind = "directory" if is_directory else "file"
            raise ReleaseArtifactError(
                f"{archive_name}: unexpected ZH archive {kind}: "
                f"{canonical!r}"
            )


def _validate_zip(path: Path, rule: ArtifactRule, source_root: Path) -> None:
    try:
        with zipfile.ZipFile(path) as archive:
            infos = archive.infolist()
            _validate_member_names(
                [info.filename for info in infos],
                root=rule.root,
                archive_name=path.name,
            )
            _validate_zh_member_set(
                path.name,
                [(info.filename, info.is_dir()) for info in infos],
                rule,
            )
            permissions: dict[str, int] = {}
            for info in infos:
                raw_mode = (info.external_attr >> 16) & 0o177777
                file_type = raw_mode & 0o170000
                if file_type == stat.S_IFLNK:
                    raise ReleaseArtifactError(
                        f"{path.name}: symbolic links are not allowed: "
                        f"{info.filename!r}"
                    )
                if file_type not in (0, stat.S_IFREG, stat.S_IFDIR):
                    raise ReleaseArtifactError(
                        f"{path.name}: special members are not allowed: "
                        f"{info.filename!r}"
                    )
                permissions[info.filename.rstrip("/")] = raw_mode & 0o777
            corrupt = archive.testzip()
            if corrupt is not None:
                raise ReleaseArtifactError(
                    f"{path.name}: corrupt ZIP member {corrupt!r}"
                )
            sizes = {
                info.filename.rstrip("/"): info.file_size
                for info in infos
                if not info.is_dir()
            }
            content = {
                contract.member: archive.read(contract.member)
                for contract in rule.content_sources
                if contract.member in sizes
            }
    except (OSError, zipfile.BadZipFile) as error:
        raise ReleaseArtifactError(f"{path.name}: invalid ZIP: {error}") from error
    _validate_required_files(path.name, sizes, rule.required_files)
    _validate_executables(path.name, permissions, rule.executable_files)
    _validate_content_sources(path.name, content, rule.content_sources, source_root)


def _validate_apk(path: Path, rule: ArtifactRule, source_root: Path) -> None:
    try:
        with zipfile.ZipFile(path) as archive:
            infos = archive.infolist()
            _validate_member_names(
                [info.filename for info in infos],
                root=None,
                archive_name=path.name,
                apk_resource_files={
                    info.filename for info in infos
                    if info.filename.startswith("res/")
                    and not info.is_dir()
                    and stat.S_IFMT(info.external_attr >> 16)
                    in (0, stat.S_IFREG)
                },
            )
            _validate_zh_member_set(
                path.name,
                [(info.filename, info.is_dir()) for info in infos],
                rule,
            )
            for info in infos:
                raw_mode = (info.external_attr >> 16) & 0o177777
                file_type = raw_mode & 0o170000
                if file_type == stat.S_IFLNK:
                    raise ReleaseArtifactError(
                        f"{path.name}: symbolic links are not allowed: "
                        f"{info.filename!r}"
                    )
                if file_type not in (0, stat.S_IFREG, stat.S_IFDIR):
                    raise ReleaseArtifactError(
                        f"{path.name}: special members are not allowed: "
                        f"{info.filename!r}"
                    )
            corrupt = archive.testzip()
            if corrupt is not None:
                raise ReleaseArtifactError(
                    f"{path.name}: corrupt APK member {corrupt!r}"
                )
            sizes = {
                info.filename.rstrip("/"): info.file_size
                for info in infos
                if not info.is_dir()
            }
            content = {
                contract.member: archive.read(contract.member)
                for contract in rule.content_sources
                if contract.member in sizes
            }
    except (OSError, zipfile.BadZipFile) as error:
        raise ReleaseArtifactError(f"{path.name}: invalid APK: {error}") from error

    actual_abis = {
        parts[1]
        for member in sizes
        if len(parts := PurePosixPath(member).parts) >= 3
        and parts[0] == "lib"
    }
    if actual_abis != set(ANDROID_ABIS):
        raise ReleaseArtifactError(
            f"{path.name}: Android ABI set mismatch; "
            f"expected={list(ANDROID_ABIS)}, actual={sorted(actual_abis)}"
        )
    _validate_required_files(path.name, sizes, rule.required_files)
    _validate_content_sources(path.name, content, rule.content_sources, source_root)


def _validate_apk_signature(path: Path, apksigner: Path) -> None:
    if apksigner.is_symlink() or not apksigner.is_file() or not os.access(
        apksigner, os.X_OK
    ):
        raise ReleaseArtifactError(
            f"{path.name}: apksigner is missing or unsafe: {apksigner}"
        )
    try:
        verification = subprocess.run(
            [
                str(apksigner),
                "verify",
                "--verbose",
                "--print-certs",
                str(path),
            ],
            check=False,
            capture_output=True,
            text=True,
        )
    except OSError as error:
        raise ReleaseArtifactError(
            f"{path.name}: apksigner failed to start: {error}"
        ) from error
    if verification.returncode != 0:
        detail = (verification.stderr or verification.stdout).strip()
        raise ReleaseArtifactError(
            f"{path.name}: Android APK signature is invalid: "
            f"{detail or 'apksigner verification failed'}"
        )


def _validate_mounted_tree(
    archive_name: str,
    mount_root: Path,
    rule: ArtifactRule,
    source_root: Path,
) -> None:
    root_path = mount_root / rule.root
    if root_path.is_symlink() or not root_path.is_dir():
        raise ReleaseArtifactError(
            f"{archive_name}: expected mounted root is missing or unsafe: "
            f"{rule.root!r}"
        )

    members: list[tuple[str, bool]] = []
    permissions: dict[str, int] = {}
    sizes: dict[str, int] = {}
    content: dict[str, bytes] = {}
    entries = list(mount_root.rglob("*"))
    for entry in entries:
        relative = entry.relative_to(mount_root).as_posix()
        if entry.is_symlink():
            raise ReleaseArtifactError(
                f"{archive_name}: symbolic links are not allowed: "
                f"{relative!r}"
            )
        try:
            mode = entry.stat().st_mode
        except OSError as error:
            raise ReleaseArtifactError(
                f"{archive_name}: cannot inspect mounted member "
                f"{relative!r}: {error}"
            ) from error
        if entry.is_dir():
            members.append((f"{relative}/", True))
            continue
        if not entry.is_file():
            raise ReleaseArtifactError(
                f"{archive_name}: special mounted member is not allowed: "
                f"{relative!r}"
            )
        members.append((relative, False))
        permissions[relative] = mode & 0o777
        sizes[relative] = entry.stat().st_size

    _validate_member_names(
        [name for name, _ in members],
        root=rule.root,
        archive_name=archive_name,
    )
    _validate_zh_member_set(archive_name, members, rule)
    for contract in rule.content_sources:
        member_path = mount_root / contract.member
        if not member_path.is_file() or member_path.is_symlink():
            continue
        try:
            content[contract.member] = member_path.read_bytes()
        except OSError as error:
            raise ReleaseArtifactError(
                f"{archive_name}: cannot read mounted member "
                f"{contract.member!r}: {error}"
            ) from error
    _validate_required_files(archive_name, sizes, rule.required_files)
    _validate_executables(archive_name, permissions, rule.executable_files)
    _validate_content_sources(
        archive_name, content, rule.content_sources, source_root
    )


def _validate_dmg(path: Path, rule: ArtifactRule, source_root: Path) -> None:
    mount_root = Path(tempfile.mkdtemp(prefix="dcss-release-dmg-"))
    attached = False
    try:
        try:
            result = subprocess.run(
                [
                    "hdiutil",
                    "attach",
                    "-nobrowse",
                    "-readonly",
                    "-mountpoint",
                    str(mount_root),
                    str(path),
                ],
                check=False,
                capture_output=True,
                text=True,
            )
        except OSError as error:
            raise ReleaseArtifactError(
                f"{path.name}: hdiutil is required to validate DMG assets: "
                f"{error}"
            ) from error
        if result.returncode != 0:
            detail = (result.stderr or result.stdout).strip()
            raise ReleaseArtifactError(
                f"{path.name}: invalid DMG: {detail or 'hdiutil attach failed'}"
            )
        attached = True
        _validate_mounted_tree(path.name, mount_root, rule, source_root)
        _validate_ad_hoc_bundle(path.name, mount_root / rule.root)
    finally:
        cleanup_error: ReleaseArtifactError | None = None
        if attached or mount_root.exists():
            try:
                detach = subprocess.run(
                    ["hdiutil", "detach", "-force", str(mount_root)],
                    check=False,
                    capture_output=True,
                    text=True,
                )
            except OSError as error:
                if attached:
                    cleanup_error = ReleaseArtifactError(
                        f"{path.name}: hdiutil detach failed: {error}"
                    )
            else:
                if detach.returncode != 0 and attached:
                    detail = (detach.stderr or detach.stdout).strip()
                    cleanup_error = ReleaseArtifactError(
                        f"{path.name}: hdiutil detach failed: "
                        f"{detail or 'hdiutil detach failed'}"
                    )
        try:
            if mount_root.exists():
                os.rmdir(mount_root)
        except OSError as error:
            cleanup_error = cleanup_error or ReleaseArtifactError(
                f"{path.name}: DMG mount point cleanup failed: {error}"
            )
        if cleanup_error is not None:
            raise cleanup_error


def _validate_ad_hoc_bundle(archive_name: str, bundle: Path) -> None:
    try:
        verification = subprocess.run(
            [
                "codesign",
                "--verify",
                "--deep",
                "--strict",
                "--verbose=4",
                str(bundle),
            ],
            check=False,
            capture_output=True,
            text=True,
        )
    except OSError as error:
        raise ReleaseArtifactError(
            f"{archive_name}: codesign is required to validate the ad-hoc "
            f"macOS application signature: {error}"
        ) from error
    if verification.returncode != 0:
        detail = (verification.stderr or verification.stdout).strip()
        raise ReleaseArtifactError(
            f"{archive_name}: ad-hoc macOS application signature is invalid: "
            f"{detail or 'codesign verification failed'}"
        )

    try:
        display = subprocess.run(
            ["codesign", "--display", "--verbose=2", str(bundle)],
            check=False,
            capture_output=True,
            text=True,
        )
    except OSError as error:
        raise ReleaseArtifactError(
            f"{archive_name}: codesign is required to inspect the ad-hoc "
            f"macOS application signature: {error}"
        ) from error
    detail = (display.stderr or display.stdout).strip()
    if display.returncode != 0 or not re.search(
        r"(?m)^Signature=adhoc$", detail
    ):
        raise ReleaseArtifactError(
            f"{archive_name}: macOS application does not have an ad-hoc "
            f"code signature: {detail or 'codesign inspection failed'}"
        )


def _validate_required_files(
    archive_name: str, sizes: dict[str, int], required_files: tuple[str, ...]
) -> None:
    for required in required_files:
        if required not in sizes:
            raise ReleaseArtifactError(
                f"{archive_name}: missing required file {required!r}"
            )
        if sizes[required] <= 0:
            raise ReleaseArtifactError(
                f"{archive_name}: required file is empty: {required!r}"
            )


def _validate_executables(
    archive_name: str, permissions: dict[str, int], executable_files: tuple[str, ...]
) -> None:
    for executable in executable_files:
        if permissions.get(executable, 0) & 0o111 == 0:
            raise ReleaseArtifactError(
                f"{archive_name}: executable bit is missing: {executable!r}"
            )


def _validate_content_sources(
    archive_name: str,
    content: dict[str, bytes],
    contracts: tuple[ContentSource, ...],
    source_root: Path,
) -> None:
    for contract in contracts:
        source = source_root / contract.source
        if source.is_symlink() or not source.is_file():
            raise ReleaseArtifactError(
                f"{archive_name}: required source file is missing or unsafe: "
                f"{contract.source!r}"
            )
        expected = source.read_bytes()
        if not expected:
            raise ReleaseArtifactError(
                f"{archive_name}: required source file is empty: {contract.source!r}"
            )
        actual = content.get(contract.member)
        if actual is None:
            continue
        if contract.normalize_crlf:
            actual = actual.replace(b"\r\n", b"\n")
        if actual != expected:
            raise ReleaseArtifactError(
                f"{archive_name}: archived content differs from "
                f"{contract.source!r}: {contract.member!r}"
            )


def _sha256(path: Path) -> str:
    digest = hashlib.sha256()
    with path.open("rb") as stream:
        for chunk in iter(lambda: stream.read(1024 * 1024), b""):
            digest.update(chunk)
    return digest.hexdigest()


def _validate_identity(tag: str, commit: str) -> None:
    if RELEASE_TAG_RE.fullmatch(tag) is None:
        raise ReleaseArtifactError(
            "release tag must match 'X.Y.Z-zhA-B-CCC' with A and B >= 1 "
            "and CCC in the range 001-999, or X.Y-trunk-NNN with NNN in 001-999"
        )
    if COMMIT_RE.fullmatch(commit) is None:
        raise ReleaseArtifactError("commit must be a lowercase 40-character SHA-1")


def _validate_source_root(source_root: Path) -> None:
    if source_root.is_symlink() or not source_root.is_dir():
        raise ReleaseArtifactError(
            f"source root does not exist or is unsafe: {source_root}"
        )


def _dmg_evidence_text(tag: str, commit: str, filename: str, digest: str) -> str:
    return (
        f"{DMG_EVIDENCE_HEADER}\n"
        f"Release tag: {tag}\n"
        f"Commit: {commit}\n"
        f"File: {filename}\n"
        f"SHA-256: {digest}\n"
        f"Verified: {DMG_EVIDENCE_CHECKS}\n"
    )


def verify_dmg(
    dmg_path: Path,
    source_root: Path,
    tag: str,
    commit: str,
    evidence_path: Path,
) -> None:
    """Fully validate one DMG on macOS and write its SHA-256 evidence."""
    _validate_identity(tag, commit)
    _validate_source_root(source_root)
    rule = next(
        item
        for item in release_rules(tag, source_root)
        if item.archive_type == "dmg"
    )
    if dmg_path.name != rule.filename:
        raise ReleaseArtifactError(
            f"DMG filename mismatch; expected={rule.filename!r}, "
            f"actual={dmg_path.name!r}"
        )
    if dmg_path.is_symlink() or not dmg_path.is_file():
        raise ReleaseArtifactError(
            f"{dmg_path.name}: DMG is missing or not a regular file"
        )
    if evidence_path.exists() or evidence_path.is_symlink():
        raise ReleaseArtifactError(
            f"DMG verification evidence already exists: {evidence_path}"
        )
    digest = _sha256(dmg_path)
    _validate_dmg(dmg_path, rule, source_root)
    if _sha256(dmg_path) != digest:
        raise ReleaseArtifactError(
            f"{dmg_path.name}: DMG changed while it was being validated"
        )
    with evidence_path.open("x", encoding="utf-8") as stream:
        stream.write(_dmg_evidence_text(tag, commit, rule.filename, digest))


def _validate_dmg_evidence(
    path: Path, evidence_path: Path, tag: str, commit: str
) -> None:
    if evidence_path.is_symlink() or not evidence_path.is_file():
        raise ReleaseArtifactError(
            f"{path.name}: DMG verification evidence is missing or unsafe: "
            f"{evidence_path}"
        )
    try:
        text = evidence_path.read_bytes().decode("utf-8")
    except (OSError, UnicodeDecodeError) as error:
        raise ReleaseArtifactError(
            f"{path.name}: DMG verification evidence is unreadable: {error}"
        ) from error
    match = DMG_EVIDENCE_RE.fullmatch(text)
    if match is None:
        raise ReleaseArtifactError(
            f"{path.name}: DMG verification evidence is malformed"
        )
    for key, expected, label in (
        ("tag", tag, "tag"),
        ("commit", commit, "commit"),
        ("file", path.name, "filename"),
    ):
        if match[key] != expected:
            raise ReleaseArtifactError(
                f"{path.name}: DMG verification evidence {label} mismatch; "
                f"expected={expected!r}, actual={match[key]!r}"
            )
    digest = _sha256(path)
    if match["sha256"] != digest:
        raise ReleaseArtifactError(
            f"{path.name}: DMG SHA-256 does not match verification evidence; "
            f"expected={match['sha256']!r}, actual={digest!r}"
        )


def validate_release(
    artifacts_dir: Path,
    source_root: Path,
    tag: str,
    commit: str,
    checksums_path: Path,
    manifest_path: Path,
    apksigner: Path,
    dmg_evidence: Path | None = None,
) -> None:
    """Validate the closed release set and write SHA256SUMS and the manifest.

    Without ``dmg_evidence`` the DMG is mounted and code-sign checked locally,
    which requires macOS. With it, the DMG bytes must match the evidence that
    ``--dmg-only`` wrote on the macOS build runner for this tag and commit.
    """
    _validate_identity(tag, commit)
    if not artifacts_dir.is_dir():
        raise ReleaseArtifactError(
            f"artifact directory does not exist: {artifacts_dir}"
        )
    _validate_source_root(source_root)

    entries = list(artifacts_dir.iterdir())
    symlinks = sorted(path.name for path in entries if path.is_symlink())
    if symlinks:
        raise ReleaseArtifactError(
            f"symbolic links in artifact set are not allowed: {symlinks}"
        )

    rules = release_rules(tag, source_root)
    expected = {rule.filename for rule in rules}
    actual = {path.name for path in entries if path.is_file()}
    directories = sorted(path.name for path in entries if path.is_dir())
    if directories:
        raise ReleaseArtifactError(
            f"unexpected directories in artifact set: {directories}"
        )
    special_entries = sorted(
        path.name
        for path in entries
        if not path.is_file() and not path.is_dir() and not path.is_symlink()
    )
    if special_entries:
        raise ReleaseArtifactError(
            f"special entries in artifact set are not allowed: {special_entries}"
        )
    missing = sorted(expected - actual)
    unexpected = sorted(actual - expected)
    if missing or unexpected:
        raise ReleaseArtifactError(
            f"artifact set mismatch; missing={missing}, unexpected={unexpected}"
        )

    for rule in rules:
        path = artifacts_dir / rule.filename
        if rule.archive_type == "zip":
            _validate_zip(path, rule, source_root)
        elif rule.archive_type == "dmg":
            if dmg_evidence is None:
                _validate_dmg(path, rule, source_root)
            else:
                _validate_dmg_evidence(path, dmg_evidence, tag, commit)
        elif rule.archive_type == "apk":
            _validate_apk(path, rule, source_root)
            _validate_apk_signature(path, apksigner)
        else:
            raise ReleaseArtifactError(
                f"{rule.filename}: unknown archive type {rule.archive_type!r}"
            )

    digests = [(rule.filename, _sha256(artifacts_dir / rule.filename)) for rule in rules]
    checksums = "".join(f"{digest}  {name}\n" for name, digest in digests)
    if "-trunk-" in tag:
        platform_scope = (
            "Included: Windows Tiles; macOS Tiles; Android\n"
            "Deferred: Linux (CI build only)\n"
        )
    else:
        platform_scope = (
            "Included: Windows Tiles; Windows Console; Linux Console x86_64; macOS Tiles; Android\n"
        )
    manifest = (
        f"Release tag: {tag}\n"
        f"Commit: {commit}\n"
        f"{platform_scope}"
        "Artifacts:\n"
        + "".join(f"- {name}: sha256:{digest}\n" for name, digest in digests)
    )
    checksums_path.write_text(checksums, encoding="utf-8")
    manifest_path.write_text(manifest, encoding="utf-8")


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--source-root", type=Path, required=True)
    parser.add_argument("--tag", required=True)
    parser.add_argument("--commit", required=True)
    parser.add_argument(
        "--dmg-only",
        type=Path,
        help="fully validate this DMG on macOS and write --evidence-out",
    )
    parser.add_argument("--evidence-out", type=Path)
    parser.add_argument("--artifacts-dir", type=Path)
    parser.add_argument("--checksums", type=Path)
    parser.add_argument("--manifest", type=Path)
    parser.add_argument("--apksigner", type=Path)
    parser.add_argument(
        "--dmg-evidence",
        type=Path,
        help="accept the DMG by its --dmg-only evidence instead of mounting it",
    )
    args = parser.parse_args()
    release_options = {
        "--artifacts-dir": args.artifacts_dir,
        "--checksums": args.checksums,
        "--manifest": args.manifest,
        "--apksigner": args.apksigner,
        "--dmg-evidence": args.dmg_evidence,
    }
    if args.dmg_only is not None:
        conflicting = [name for name, value in release_options.items() if value]
        if conflicting:
            parser.error(f"--dmg-only cannot be combined with {conflicting}")
        if args.evidence_out is None:
            parser.error("--dmg-only requires --evidence-out")
    else:
        if args.evidence_out is not None:
            parser.error("--evidence-out requires --dmg-only")
        missing = [
            name
            for name, value in release_options.items()
            if value is None and name != "--dmg-evidence"
        ]
        if missing:
            parser.error(f"release mode requires {missing}")
    try:
        if args.dmg_only is not None:
            verify_dmg(
                args.dmg_only,
                args.source_root,
                args.tag,
                args.commit,
                args.evidence_out,
            )
        else:
            validate_release(
                args.artifacts_dir,
                args.source_root,
                args.tag,
                args.commit,
                args.checksums,
                args.manifest,
                args.apksigner,
                args.dmg_evidence,
            )
    except ReleaseArtifactError as error:
        parser.error(str(error))
    if args.dmg_only is not None:
        print(f"OK: validated macOS DMG {args.dmg_only.name} for {args.tag}")
    else:
        print(
            f"OK: validated {len(artifact_rules(args.tag))} platform packages for {args.tag}"
        )
    return 0


if __name__ == "__main__":
    raise SystemExit(main())

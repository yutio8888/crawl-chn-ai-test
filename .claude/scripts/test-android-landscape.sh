#!/usr/bin/env bash
# Exercise the Android launcher and dungeon on a portrait-natural test device.
# Requires adb, Python 3 with Pillow, default orientation and compact controls.
# Installs with -r and creates or resumes the dedicated "landtest" character.
# Resets wm size/density on exit. Use an unlocked, disposable test device.
#
# Usage: test-android-landscape.sh [options]
#   --apk PATH          Signed APK (default: local app-debug.apk)
#   --package ID        Override APK application ID (fallback: org.develz.crawl)
#   --serial SERIAL     adb device (default: ADB_SERIAL or the only device)
#   --output-dir DIR    Screenshots and diagnostic logs
#   --launcher-wait N   Seconds to settle after rotation (default: 3)
#   --game-wait N       Seconds to settle after input/resize (default: 3)
#   --stage-timeout N   Startup phase timeout in seconds (default: 120)
#   --help              Show this help.

set -euo pipefail

die() { echo "ERROR: $*" >&2; exit 1; }

root="$(cd "$(dirname "$0")/../.." && pwd)"
apk="$root/crawl-ref/source/android-project/app/build/outputs/apk/debug/app-debug.apk"
serial="${ADB_SERIAL:-}"
out="/tmp/dcss-landscape-$(date +%Y%m%d-%H%M%S)"
launcher_wait=3
game_wait=3
stage_timeout=120
package=""
while (( $# )); do
    case "$1" in
        -h|--help) sed -n '2,/^$/s/^# *//p' "$0"; exit 0 ;;
        --apk|--package|--serial|--output-dir|--launcher-wait|--game-wait|--stage-timeout)
            [[ -n "${2:-}" ]] || die "$1 requires a value" ;;
        *) die "unknown option: $1" ;;
    esac
    case "$1" in
        --apk) apk=$2 ;;
        --package) package=$2 ;;
        --serial) serial=$2 ;;
        --output-dir) out=$2 ;;
        --launcher-wait) launcher_wait=$2 ;;
        --game-wait) game_wait=$2 ;;
        --stage-timeout) stage_timeout=$2 ;;
    esac
    shift 2
done
[[ "$launcher_wait" =~ ^[0-9]+$ && "$game_wait" =~ ^[0-9]+$ &&
   "$stage_timeout" =~ ^[1-9][0-9]*$ ]] || die "invalid wait or timeout"
[[ -f "$apk" ]] || die "APK not found: $apk"

apk_package()
{
    local tool id sdk="${ANDROID_HOME:-${ANDROID_SDK_ROOT:-}}"
    for tool in aapt2 aapt "${sdk}"/build-tools/*/aapt2; do
        command -v "$tool" >/dev/null || continue
        if id="$("$tool" dump badging "$apk" 2>/dev/null |
                sed -n "s/^package: name='\([^']*\)'.*/\1/p")" && [[ -n "$id" ]]; then
            echo "$id"
            return
        fi
    done
    apkanalyzer manifest application-id "$apk" 2>/dev/null
}

if [[ -z "$package" ]]; then
    if ! package="$(apk_package)" || [[ -z "$package" ]]; then
        package=org.develz.crawl
        echo "Cannot read APK application ID, using $package" >&2
    fi
fi
[[ "$package" =~ ^[A-Za-z][A-Za-z0-9_]*(\.[A-Za-z][A-Za-z0-9_]*)+$ ]] || die "invalid package: $package"
# Activity classes stay in the Java namespace for suffixed application IDs.
launcher="$package/org.develz.crawl.DCSSLauncher"
game="$package/org.develz.crawl.DungeonCrawlStoneSoup"
short_game="$game"
if [[ "$package" == org.develz.crawl ]]; then
    short_game="$package/.DungeonCrawlStoneSoup"
fi
python3 -c 'from PIL import Image'
if [[ -z "$serial" ]]; then
    serial="$(adb devices | awk '$2=="device" {print $1}')"
    [[ -n "$serial" && "$serial" != *$'\n'* ]] || die "select one adb device with --serial"
fi
device() { adb -s "$serial" "$@"; }
shell() { device shell "$@"; }
key() { shell input keyevent "$@"; sleep "$game_wait"; }
mkdir -p "$out"
log="$out/full-logcat.txt"
app_log="$out/app-logcat.txt"
xml="/sdcard/dcss-landscape-$$.xml"
auto="$(shell settings get system accelerometer_rotation)"
rotation="$(shell settings get system user_rotation)"
font="$(shell settings get system font_scale)"

restore_setting()
{
    if [[ "$2" == null ]]; then
        shell settings delete system "$1"
    else
        shell settings put system "$1" "$2"
    fi
}

cleanup()
{
    local rc=$?
    set +e
    if (( rc )) && device get-state >/dev/null 2>&1; then
        device exec-out screencap -p > "$out/failure.png"
        device logcat -b all -d > "$log"
        echo "Failure evidence: $out" >&2
    fi
    shell rm -f "$xml"
    shell am force-stop "$package" || rc=1
    shell wm size reset || rc=1
    shell wm density reset || rc=1
    restore_setting user_rotation "$rotation" || rc=1
    restore_setting accelerometer_rotation "$auto" || rc=1
    restore_setting font_scale "$font" || rc=1
    exit "$rc"
}

check_log()
{
    device get-state >/dev/null || die "device disconnected"
    device logcat -b all -d -v threadtime > "$log"
    # Threadtime column 3 is the emitting PID. System-server events
    # identify the app by package or component instead.
    awk -v pid="$app_pid" '$3 == pid' "$log" > "$app_log"
    if grep -E 'FATAL EXCEPTION|Fatal signal|SDL.*onDestroy\(|wm_on_destroy_called.*DungeonCrawlStoneSoup' "$app_log" ||
        awk -v pkg="$package" -v full="$game" -v short="$short_game" '
        /am_(anr|crash)/ && index($0, "," pkg ",") ||
        ($0 ~ /ANR in/ && $NF == pkg) ||
        /wm_relaunch/ && (index($0, full) || index($0, short)) { print; failed = 1 }
        END { exit !failed }
    ' "$log"; then
        die "crash, ANR or Activity restart"
    fi
}

wait_phase()
{
    local deadline=$((SECONDS + stage_timeout))
    while (( SECONDS < deadline )); do
        check_log
        if grep -E "AndroidStartup.*phase=$1([[:space:]]|$)" "$app_log"; then return; fi
        sleep 1
    done
    die "timeout waiting for $1"
}

# Check the client-side instance too. A framework ActivityRecord token can
# survive a configuration relaunch in the same process.
identity=""
check_game()
{
    local current pid
    check_log
    pid="$(shell pidof "$package")" || die "game process exited"
    [[ "$pid" == "$app_pid" ]] || die "game process restarted"
    shell dumpsys activity activities > "$out/activity.txt"
    awk -v full="$game" -v short="$short_game" '
        /mResumedActivity|topResumedActivity/ {
            for (i = 1; i <= NF; ++i) if ($i == full || $i == short) found = 1
        }
        END { exit !found }
    ' "$out/activity.txt" || die "dungeon is not resumed"
    shell dumpsys activity top > "$out/top.txt"
    current="$(awk -v full="$game" -v short="$short_game" '
        $1 == "ACTIVITY" { active = ($2 == full || $2 == short) }
        active && /Local Activity .* State:/ { print $3; exit }
    ' "$out/top.txt")"
    [[ -n "$current" ]] || die "missing Activity"
    local window
    window="$(awk '/SDL .*Window size:/ { size=$NF } END {print size}' "$app_log")"
    echo "$1 pid=$pid activity=$current surface=$window" | tee -a "$out/continuity.txt"
    [[ -z "$identity" || "$identity" == "$pid:$current" ]] || die "game restarted"
    identity="$pid:$current"
}

# Resolve taps from resource IDs, independent of the app locale.
dump_ui()
{
    shell uiautomator dump "$xml" >/dev/null
    shell cat "$xml" > "$out/$1.xml"
}

button()
{
    python3 - "$out/$1.xml" "$2" "$1" <<'PY'
import re
import sys
import xml.etree.ElementTree as ET

nodes = list(ET.parse(sys.argv[1]).iter("node"))

def rect(node):
    return list(map(int, re.findall(r"\d+", node.get("bounds"))))

bounds = {n.get("resource-id").split("/")[-1]: rect(n) for n in nodes}
key = sys.argv[2]
if key not in bounds and key != "restore":
    sys.exit(f"missing {key} in {sys.argv[1]}")
if key == "startButton":
    x, _, right, _ = bounds["launcherScroll"]
    if abs(right - x - 1280) > 1 or abs(x + right - 1920) > 128:
        sys.exit("launcher not centred at 640dp")
elif key == "restore":
    # The programmatically created restore button has no resource ID.
    buttons = [n for n in nodes if n.get("clickable") == "true" and n.get("content-desc")]
    if len(buttons) != 1 or buttons[0].get("text").rstrip("\ufe0e") != "⌨":
        sys.exit("expected a single keyboard restore button")
    bounds[key] = rect(buttons[0])
    x, y, right, bottom = bounds[key]
    if right - x < 96 or bottom - y < 96 or x > 320 or y < 1100:
        sys.exit("restore button too small or outside bottom left corner")
elif key == "key_mobile_inventory":
    left = bounds["key_mobile_menu"]
    expand = bounds["key_mobile_expand"]
    inventory = bounds[key]
    pickup = bounds["key_mobile_pickup"]
    width = expand[2] - left[0]
    stage = sys.argv[3]
    if width < (400 if stage == "tablet" else 312) or width != pickup[2] - inventory[0]:
        sys.exit(f"{stage} wings are narrow or asymmetric")
    height = left[3] - left[1]
    for row, names in enumerate((("inventory", "pickup"), ("explore", "autofight", "autofire"))):
        for col, name in enumerate(names):
            x = inventory[0] + col * width // len(names)
            y = left[1] + row * height
            if bounds["key_mobile_" + name] != [x, y, x + width // len(names), y + height]:
                sys.exit(f"{stage} misaligned wing button: {name}")
    print(f"{stage} wings: {width}px each, rows {height}px", file=sys.stderr)
elif key == "key_mobile_explore":
    for name in ("inventory", "pickup", "autofight", "autofire"):
        if "key_mobile_" + name in bounds:
            sys.exit(f"unexpected gameplay key in inventory: {name}")
    x, y, right, bottom = bounds[key]
    if x != bounds["key_context_0"][0] or bottom != bounds["key_context_0"][1]:
        sys.exit("confirm is not directly above the first context key")
x, y, right, bottom = bounds[key]
print((x + right) // 2, (y + bottom) // 2)
PY
}

capture()
{
    device exec-out screencap -p > "$out/$1.png"
    python3 - "$out/$1.png" "$2" "${3:-}" <<'PY'
import sys
from PIL import Image, ImageStat

path, size, before = sys.argv[1:]
image = Image.open(path, formats=["PNG"])
if image.size != tuple(map(int, size.split("x"))):
    sys.exit(f"{path}: expected {size}, got {image.size}")
gray = image.convert("L")
if ImageStat.Stat(gray).stddev[0] < 5:
    sys.exit(f"{path}: blank frame")
print(path, size)
if size == "2560x1600":
    # The wide message pane has a continuous gold rule across the centre,
    # above at least four reading lines. An overlay has no such divider.
    rgb = image.convert("RGB")
    for y in range(1100, 1450):
        r, g, b = rgb.getpixel((1280, y))
        if r > g > b and r > 85 and all(rgb.getpixel((x, y)) == (r, g, b)
                                        for x in range(800, 1760, 16)):
            print(f"Message pane starts at y={y}")
            break
    else:
        sys.exit("missing tablet message pane")
    for box in ((200, 10, 550, 440), (2110, 0, 2460, 320)):
        if gray.crop(box).getextrema()[1] < 60:
            sys.exit("blank tablet map or status panel")
if before:
    original = Image.open(before).convert("L")
    # Exclude the system cutout gutter, which stays lit even with a missing HUD.
    for x in (140, image.width - 320):
        box = (x, 0, x + 180, 300)
        lit = ImageStat.Stat(original.crop(box)).mean[0]
        dim = ImageStat.Stat(gray.crop(box)).mean[0]
        print(f"HUD x={x}: {lit:.2f} -> {dim:.2f}")
        if not 0.2 * lit < dim < 0.75 * lit:
            sys.exit("missing HUD or scrim")
PY
}

echo "Installing $apk ($package) on $serial"
device install -r "$apk"
trap cleanup EXIT
trap 'exit 130' INT TERM
shell am force-stop "$package"
shell settings put system accelerometer_rotation 0
shell settings put system user_rotation 0
shell settings put system font_scale 1.0
# Density changes relaunch the Activity. Keep 2 px/dp for every live resize.
shell wm density 320
shell wm size 1000x1920
device logcat -b all -c
: > "$out/continuity.txt"
shell am start -W -n "$launcher"
app_pid="$(shell pidof "$package")" || die "launcher did not start"
shell settings put system user_rotation 1
sleep "$launcher_wait"
dump_ui launcher
capture 01-p2-launcher-landscape 1920x1000
coords="$(button launcher startButton)"
read -r x y <<< "$coords"
shell input tap "$x" "$y"
# loading_screen_close waits for a key *before* native_initialize_complete.
wait_phase maps_complete
if ! grep -q 'phase=native_initialize_complete' "$app_log"; then
    key KEYCODE_SPACE
fi
wait_phase native_initialize_complete
wait_phase startup_menu_ready
sleep "$game_wait"
saves="$(shell ls "/sdcard/Android/data/$package/files/saves")"
new_game=yes
if grep -Fxq landtest.cs <<< "$saves"; then new_game=no; fi
key KEYCODE_DEL
shell input text landtest
key KEYCODE_ENTER
if [[ "$new_game" == yes ]]; then
    # Default species, background and starting weapon.
    key KEYCODE_A
    key KEYCODE_A
    key KEYCODE_A
fi
wait_phase dungeon_ready
sleep "$game_wait"
check_game phone
dump_ui phone
button phone key_mobile_inventory >/dev/null
capture 00-p2-phone-dungeon-ergo 1920x1000
key KEYCODE_I
check_game inventory
grep 'AndroidKeyboard.*context=' "$app_log" | tail -1 | grep 'context=1 screen=1 ' \
    || die "inventory did not open"
dump_ui inventory
button inventory key_mobile_explore >/dev/null
capture 02-p2-phone-menu-scrim 1920x1000 "$out/00-p2-phone-dungeon-ergo.png"

shell wm size 1600x2560
sleep "$game_wait"
key KEYCODE_ESCAPE
check_game tablet
dump_ui tablet
button tablet key_mobile_inventory >/dev/null
capture 03-p2-tablet-wide-dungeon 2560x1600

shell wm size 1440x1920
sleep "$game_wait"
check_game foldable
dump_ui foldable
coords="$(button foldable key_mobile_expand)"
read -r x y <<< "$coords"
capture 04-p2-foldable-960x720 1920x1440

shell input swipe "$x" "$y" "$x" "$y" 1000
sleep "$game_wait"
check_game collapsed
dump_ui collapsed
if grep -q 'key_mobile_' "$out/collapsed.xml"; then die "wings still visible"; fi
capture 05-p2-wings-collapsed 1920x1440
coords="$(button collapsed restore)"
read -r x y <<< "$coords"
shell input tap "$x" "$y"
sleep "$game_wait"
dump_ui restored
button restored key_mobile_expand >/dev/null
check_game restored
echo "Landscape checks passed: $out"

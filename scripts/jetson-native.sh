#!/usr/bin/env bash
set -euo pipefail

usage() {
    echo "Usage: bash scripts/jetson-native.sh {check|deploy|install|start|rollback} user@host [remote-install-dir]" >&2
    exit 2
}
[[ ( $# == 2 || $# == 3 ) && -n $2 && $2 != -* ]] || usage
target=$2
bindir=${3:-WorkProjects/LaserScan/Release}
bindir=${bindir#\~/}
# Resolve relative paths on the Jetson, never against the build user's home.
[[ $bindir =~ ^[a-zA-Z0-9_./-]+$ && /${bindir}/ != */../* ]] || usage
binary="$(dirname "$0")/../build/jetson-arm64/WeildScanner"

preflight="bindir='$bindir'
"'
set -eu
test "$(uname -m)" = aarch64 || { echo "Expected aarch64" >&2; exit 1; }
if [ -r /proc/device-tree/model ]; then tr -d "\000" </proc/device-tree/model; echo; fi
if [ -r /etc/nv_tegra_release ]; then head -1 /etc/nv_tegra_release; fi
getconf GNU_LIBC_VERSION
dpkg-query -W libqt5core5a libqt5widgets5 libqt5network5 2>/dev/null || true
if command -v pkg-config >/dev/null; then pkg-config --modversion opencv4 || true; fi
if [ "$bindir" = WorkProjects/LaserScan/Release ] && [ ! -d "$HOME/WorkProjects" ] && [ -d "$HOME/WorkPrects" ]; then
    bindir=WorkPrects/LaserScan/Release
fi
case "$bindir" in
    /*) ;;
    *) bindir="$HOME/$bindir" ;;
esac
app="${bindir%/}/WeildScanner"
echo "Target: $app"
'

# This runs in the SSH user's shell. Do not expand DISPLAY on the build host.
launch=
if [[ $1 == start || $1 == deploy ]]; then
    launch=$(cat <<'REMOTE'
test -x "$app" || { echo "Executable missing: $app" >&2; exit 1; }
cd "$bindir"
uid=$(id -u)
existing=$(pgrep -u "$uid" -x WeildScanner || true)
if [ -n "$existing" ]; then
    echo "WeildScanner already running (PID $existing). Close it and run start to use the installed version."
    exit 0
fi

# The local desktop may use :1 or a GDM cookie outside ~/.Xauthority.
runtime=/run/user/$uid
if [ -d "$runtime" ]; then export XDG_RUNTIME_DIR="$runtime"; fi
session=$(systemctl --user show-environment 2>/dev/null | grep -E '^(DISPLAY|XAUTHORITY)=' || true)
desktop=$(printf '%s\n' "$session" | sed -n 's/^DISPLAY=:\([0-9][0-9]*\)\(\.[0-9]*\)\?$/\1/p')
authority=$(printf '%s\n' "$session" | sed -n 's/^XAUTHORITY=//p')
unset DISPLAY
for socket in "/tmp/.X11-unix/X${desktop:-0}" /tmp/.X11-unix/X[0-9]*; do
    [ -S "$socket" ] || continue
    export DISPLAY=":${socket##*/X}"
    for cookie in "$authority" "$runtime/gdm/Xauthority" "$HOME/.Xauthority" "${XAUTHORITY:-}"; do
        [ -r "$cookie" ] || continue
        export XAUTHORITY="$cookie"
        if ! command -v xdpyinfo >/dev/null || timeout 3s xdpyinfo >/dev/null 2>&1; then
            break 2
        fi
    done
    unset DISPLAY
done
if [ -z "${DISPLAY:-}" ]; then
    echo "No accessible X11 display for $(id -un). Log in to the Jetson desktop as this user, then run start." >&2
    exit 1
fi

log="$bindir/WeildScanner.log"
echo "Starting cameras on DISPLAY=$DISPLAY. Log: $log"
nohup "$app" -platform xcb </dev/null >"$log" 2>&1 &
pid=$!
sleep 2
if ! kill -0 "$pid" 2>/dev/null; then
    echo "WeildScanner exited during startup." >&2
    tail -n 20 "$log" >&2
    exit 1
fi
echo "WeildScanner running (PID $pid)."
REMOTE
)
fi

case "$1" in
    check) ssh -n "$target" "$preflight" ;;
    start) ssh -nT "$target" "$preflight$launch" ;;
    deploy|install)
        [[ -s $binary ]] || { echo "Missing $binary. Build Dockerfile.jetson first." >&2; exit 1; }
        digest=$(sha256sum < "$binary")
        digest=${digest%% *}
        ssh -T "$target" "$preflight
            digest=$digest
        "'
            mkdir -p "$bindir"
            tmp=$(mktemp "$app.XXXXXXXX")
            trap "rm -f -- \"$tmp\" \"$tmp.previous\"" EXIT
            cat > "$tmp"
            printf "%s  %s\n" "$digest" "$tmp" | sha256sum -c -
            chmod 755 "$tmp"
            ldd "$tmp"
            LD_BIND_NOW=1 timeout 30s "$tmp" -platform offscreen --smoke --synthetic --quit-after-ms=1500
            if [ -f "$app" ] && ! cmp -s "$tmp" "$app"; then
                cp -p -- "$app" "$tmp.previous"
                mv -fT -- "$tmp.previous" "$app.previous"
            fi
            mv -fT -- "$tmp" "$app"
            echo "Installed $app."
        '"$launch" < "$binary" ;;
    rollback)
        ssh -n "$target" "$preflight"'
            test -f "$app.previous" || { echo "No previous binary." >&2; exit 1; }
            mv -fT -- "$app.previous" "$app"
            echo "Restored $app. Restart the application."
        ' ;;
    *) usage ;;
esac

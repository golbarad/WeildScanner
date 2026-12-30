#!/usr/bin/env bash
set -euo pipefail

usage() {
    echo "Usage: bash scripts/jetson.sh {check|deploy|rollback} user@host [5|6]" >&2
    exit 2
}

action=${1:-}
target=${2:-}
qt=${3:-6}
[[ -n $target && $target != -* && $# -le 3 ]] || usage
case "$action" in
    check|rollback) [[ $# == 2 ]] || usage ;;
    deploy) [[ $qt == 5 || $qt == 6 ]] || usage ;;
    *) usage ;;
esac

# Only the validated Qt major enters the remote shell command. SSH handles
# authentication and verification of the host key as configured by the user.
check='
set -eu
uname -sm
if [ -r /etc/os-release ]; then grep "^PRETTY_NAME=" /etc/os-release; fi
if [ -r /etc/nv_tegra_release ]; then head -1 /etc/nv_tegra_release; fi
platform=$(docker version --format "{{.Server.Os}}/{{.Server.Arch}}")
echo "Docker server: $platform"
if [ "$platform" != linux/arm64 ]; then
    echo "Expected a Linux ARM64 Docker server on the Jetson." >&2
    exit 1
fi
'
case "$action" in
    check) ssh -n "$target" "$check" ;;
    rollback)
        ssh -n "$target" "$check"'
            docker tag weildscanner:previous weildscanner:current
            echo "Rollback complete. Relaunch the application."
        ' ;;
    deploy)
        cd "$(dirname "$0")/.."
        # Include working-tree edits, but never ship .git, build/, keys or settings.
        tar -czf - .devcontainer/Dockerfile .dockerignore CMakeLists.txt \
            main.cpp mainwindow.{cpp,h,ui} apcamera/*.{cpp,h} logger/*.{cpp,h} \
            weild_processor/*.{cpp,h} tests/*.cpp |
        ssh -T "$target" "$check
            qt=$qt
        "'
            docker build --target runtime --build-arg QT_MAJOR="$qt" \
                -t weildscanner:candidate -f .devcontainer/Dockerfile -
            image=$(docker image inspect --format "{{.Id}}" weildscanner:candidate)
            docker run --rm --network none "$image" \
                -platform offscreen --synthetic --smoke --quit-after-ms=1000
            old=$(docker image inspect --format "{{.Id}}" weildscanner:current 2>/dev/null || true)
            if [ -n "$old" ] && [ "$old" != "$image" ]; then
                docker tag "$old" weildscanner:previous
            fi
            docker tag "$image" weildscanner:current
            echo "Deployed $image. Relaunch the application."
        ' ;;
esac

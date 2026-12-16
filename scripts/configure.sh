#!/usr/bin/env bash
set -euo pipefail

cd "$(dirname "$0")/.."

echo 'initializing the submodules...'

while IFS= read -r path; do
    case "$path" in
        3rdlibs/*) ;;
        *) continue ;;
    esac

    echo "initializing $path..."
    git submodule update --init --depth 1 "$path"
done < <(git config -f .gitmodules --get-regexp '^submodule\..*\.path$' | awk '{print $2}')

echo 'initialize done!'

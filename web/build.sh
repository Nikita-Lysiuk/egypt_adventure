#!/usr/bin/env bash
# Builds the browser version into web/dist. Requires Emscripten (emcmake on PATH).
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"

# Emscripten needs Python >= 3.10; macOS's /usr/bin/python3 is older. Pick a newer one if present.
if [ -z "${EMSDK_PYTHON:-}" ]; then
	for py in python3.15 python3.14 python3.13 python3.12 python3.11 python3.10 /opt/homebrew/bin/python3 python3; do
		if command -v "$py" >/dev/null && "$py" -c 'import sys; sys.exit(sys.version_info < (3, 10))'; then
			export EMSDK_PYTHON="$(command -v "$py")"; break
		fi
	done
fi
emcmake cmake -S "$ROOT" -B "$ROOT/build-web" -DCMAKE_BUILD_TYPE=Release
cmake --build "$ROOT/build-web" -j"$(getconf _NPROCESSORS_ONLN)" --target EgyptAdventure
echo "Built: $ROOT/web/dist. Serve with: python3 -m http.server -d \"$ROOT/web\" 8000"

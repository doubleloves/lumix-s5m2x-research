#!/bin/sh
# blindkey launcher for Linux/macOS.
# Example: ./run.sh probe
#          ./run.sh scan --window window.bin --pkg /path/to/S5m2XV27.bin
cd "$(dirname "$0")" || exit 1

# Prefer a local virtualenv if present; otherwise use python3.
if [ -x "./.venv/bin/python" ]; then
    PY="./.venv/bin/python"
else
    PY="python3"
fi

exec "$PY" blindkey.py "$@"

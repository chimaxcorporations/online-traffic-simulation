#!/usr/bin/env bash
set -euo pipefail
command -v sumo >/dev/null || { echo "SUMO not found in PATH"; exit 1; }
echo "SUMO OK: $(sumo --version | head -n 1)"
echo "Environment looks OK."

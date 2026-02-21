#!/usr/bin/env bash
set -euo pipefail
PORT="${1:-8813}"
DT="${2:-0.1}"

# Example: sumo -c sumo/scenario.sumocfg --remote-port 8813 --step-length 0.1
sumo -c sumo/scenario.sumocfg --remote-port "$PORT" --step-length "$DT"

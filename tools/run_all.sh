#!/usr/bin/env bash
set -euo pipefail

PORT="${1:-8813}"
DT="${2:-0.1}"

# Start SUMO in background, then run ns-3
# Note: SUMO will keep running until scenario end; ns-3 must connect to TraCI port.
./tools/run_sumo.sh "$PORT" "$DT" &
SUMO_PID=$!

# Give SUMO a moment to open the TraCI port
sleep 1

./tools/run_ns3.sh "$PORT" "$DT" || true

# Cleanup
kill "$SUMO_PID" 2>/dev/null || true

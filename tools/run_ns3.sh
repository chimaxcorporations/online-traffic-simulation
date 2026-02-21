#!/usr/bin/env bash
set -euo pipefail
PORT="${1:-8813}"
DT="${2:-0.1}"

# Adjust ns-3 path depending on whether you use a submodule or external checkout.
# If ns-3 is added as a submodule at third_party/ns-3:
if [[ -d "third_party/ns-3" ]]; then
  cd third_party/ns-3
  ./ns3 run "scratch/per_sumo_online.cc --port=$PORT --dt=$DT"
else
  echo "ns-3 not found at third_party/ns-3. Add it as a submodule or adjust this script."
  exit 1
fi

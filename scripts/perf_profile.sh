#!/usr/bin/env bash
set -euo pipefail

PROC_NAME="${1:-telemetry_collector}"
DURATION="${2:-10}"
OUT="perf_profile_${PROC_NAME}_$(date +%Y%m%d_%H%M%S).log"

echo "timestamp,proc_name,pid,cpu_percent,mem_percent,rss_kb,vsz_kb" > "$OUT"

for ((i=0; i<DURATION; i++)); do
  TS="$(date +%s)"
  ps -C "$PROC_NAME" -o pid=,%cpu=,%mem=,rss=,vsz= | while read -r PID CPU MEM RSS VSZ; do
    echo "$TS,$PROC_NAME,$PID,$CPU,$MEM,$RSS,$VSZ" >> "$OUT"
  done
  sleep 1
done

echo "[OK] Profiling complete: $OUT"

# Bring-Up and Performance Runbook

## Goal
Demonstrate a lean system-software flow for Linux bring-up validation and performance analysis.

## Steps
1. Validate Linux kernel source location and build prerequisites.
2. Build user-space telemetry tooling.
3. Run telemetry and collect baseline metrics.
4. Profile runtime behavior and compare against baseline.
5. Document findings and recommended optimizations.

## Commands
```bash
bash scripts/kernel_build_check.sh /path/to/linux-source
make
./telemetry_collector --interval 1 --samples 10 --output telemetry.log
bash scripts/perf_profile.sh telemetry_collector 10
```

## Expected Outputs
- `telemetry.log`: Timestamped CPU and memory utilization snapshots.
- `perf_profile_*.log`: Process-level CPU/memory profile samples.

## Example Optimization Loop
- Capture baseline metrics.
- Apply code or configuration change.
- Re-run telemetry + perf profile.
- Compute deltas and retain evidence in commit notes.

## Production Hardening Ideas
- Export metrics to Prometheus endpoint.
- Add CI pipeline for cross-compile + static analysis.
- Add unit tests for parser helpers and failure paths.
- Extend support for cgroup-aware metrics in containerized environments.

# Arm Linux System Software Bring-Up and Performance POC

This proof-of-concept demonstrates a practical, role-aligned workflow for Linux system software engineering:
- Configure and validate kernel build prerequisites
- Build a C-based user-space telemetry component
- Run lightweight performance sampling and persist outputs
- Document bring-up and profiling steps for team execution

## Repository Structure
- `src/telemetry_collector.c`: C program that samples Linux CPU and memory usage from `/proc`
- `Makefile`: Build targets for the collector
- `scripts/kernel_build_check.sh`: Sanity checks for kernel config/build workflow
- `scripts/perf_profile.sh`: Captures process-level resource usage snapshots
- `docs/bringup_runbook.md`: End-to-end bring-up and validation flow

## Build
```bash
make
```

## Run
```bash
./telemetry_collector --interval 1 --samples 5 --output telemetry.log
```

## Kernel Build Check (simulated guardrails)
```bash
bash scripts/kernel_build_check.sh /path/to/linux-source
```

## Performance Sampling
```bash
bash scripts/perf_profile.sh telemetry_collector 5
```

## Notes
- Intended for Linux hosts.
- Uses only standard interfaces from `/proc` and common shell tooling.
- Designed to demonstrate system-software reasoning, observability, and reproducible execution.

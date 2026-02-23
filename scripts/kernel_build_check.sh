#!/usr/bin/env bash
set -euo pipefail

KERNEL_SRC="${1:-}"

if [[ -z "$KERNEL_SRC" ]]; then
  echo "Usage: $0 /path/to/linux-source"
  exit 1
fi

if [[ ! -d "$KERNEL_SRC" ]]; then
  echo "[ERROR] Kernel source directory not found: $KERNEL_SRC"
  exit 1
fi

if [[ ! -f "$KERNEL_SRC/Makefile" ]]; then
  echo "[ERROR] Missing kernel Makefile in: $KERNEL_SRC"
  exit 1
fi

echo "[INFO] Kernel source path validated: $KERNEL_SRC"

echo "[INFO] Suggested workflow:"
echo "  1) make -C $KERNEL_SRC defconfig"
echo "  2) make -C $KERNEL_SRC -j\$(nproc)"
echo "  3) Run kernel selftests relevant to platform changes"
echo "  4) Validate boot logs and module loading on target/simulator"

echo "[OK] Pre-build checks completed"

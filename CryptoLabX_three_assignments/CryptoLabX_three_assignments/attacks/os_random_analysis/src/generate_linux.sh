#!/bin/bash
# Generate at least 1 MiB from Linux /dev/urandom and OpenSSL.
set -e

SCRIPT_DIR="$(cd "$(dirname "$0")" && pwd)"
BASE_DIR="$(dirname "$SCRIPT_DIR")"
OUT_DIR="$BASE_DIR/outputs"
mkdir -p "$OUT_DIR"

# 1 MiB = 1,048,576 bytes
head -c 1048576 /dev/urandom > "$OUT_DIR/linux_urandom.bin"

if command -v openssl >/dev/null 2>&1; then
    openssl rand -out "$OUT_DIR/openssl_rand.bin" 1048576
else
    echo "OpenSSL is not installed. Install it and run this script again."
    exit 1
fi

echo "Generated:"
ls -lh "$OUT_DIR/linux_urandom.bin" "$OUT_DIR/openssl_rand.bin"

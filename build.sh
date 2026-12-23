#!/usr/bin/env bash
# Rebuild stockvault.wasm from the C sources (needs: pip install ziglang, npm i -g wasm-opt)
set -e
cd "$(dirname "$0")/src"
python3 -m ziglang cc -target wasm32-wasi -O2 -s -Ishim -include conio.h -Wno-everything -o ../stockvault.raw.wasm *.c
wasm-opt ../stockvault.raw.wasm -all --strip-debug --asyncify \
  --pass-arg=asyncify-imports@env.sv_getch,wasi_snapshot_preview1.fd_read -O2 -o ../stockvault.wasm
rm ../stockvault.raw.wasm

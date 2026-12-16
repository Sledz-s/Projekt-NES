#!/usr/bin/bash

set -e

echo "=== BUILD FILES ==="
python3 tool/Math.py

echo "=== BUILD ROM ==="
cmake --build build --target rom.nes

echo
echo "=== GENERATE ASM ==="
python3 tool/GenerateASM.py

echo
echo "=== RUN MESEN ==="
~/Mesen build/rom.nes
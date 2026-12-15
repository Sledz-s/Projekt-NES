
#!/usr/bin/bash

set -e

echo "=== BUILD FILES ==="
python3 tool/Math.py

echo "=== BUILD ROM ==="
cmake --build build --target rom.nes

echo
echo "=== GENERATE ASM ==="
cmake --build build --target rom_asm

echo
echo "=== RUN MESEN ==="
~/Mesen build/rom.nes

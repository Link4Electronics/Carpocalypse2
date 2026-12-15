#!/bin/sh
# Compares assembly with its C in the SH4 simulator. From this folder:
#   sh sh4_run.sh sh4_geom.c ../../src/carma2/common/sh4/geom.S NAME...
test=$1
asm=$2
shift 2
defines=
for name in "$@"; do defines="$defines -DC2_ASM_$name"; done
bin=${SH_ELF:-/g/DreamSDK/opt/toolchains/dc/sh-elf/bin}
elf=${TEMP:-/tmp}/sh4_test.elf
"$bin/sh-elf-gcc.exe" -ml -m4-single-only -O2 -fno-strict-aliasing -fno-math-errno -ffreestanding \
    -nostartfiles -nostdlib -Wl,-e,start -Wl,-Ttext=0x10000 $INC $defines \
    sh4_sim_crt.S "$test" "$asm" -lm -lgcc -o "$elf" || exit 1
"$bin/sh-elf-run.exe" "$elf"
status=$?
echo "$test: exit=$status"
exit $status

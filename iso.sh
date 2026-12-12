#!/bin/sh
set -e
. ./build.sh

mkdir -p BuildISO
mkdir -p BuildISO/boot
mkdir -p BuildISO/boot/grub

cp $SYSROOT/boot/dOS.kernel BuildISO/boot/dOS.kernel
cat > BuildISO/boot/grub/grub.cfg << EOF
set timeout="0"
menuentry "dOS" {
	multiboot /boot/dOS.kernel
}
EOF
grub-mkrescue -o dOS.iso BuildISO

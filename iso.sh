#!/bin/sh
set -e
. ./build.sh

mkdir -p BuildISO
mkdir -p BuildISO/boot
mkdir -p BuildISO/boot/grub

cp $SYSROOT/boot/dOS.kernel BuildISO/boot/dOS.kernel

PROGRAM=${1:-shell}
cp $SYSROOT/usr/bin/$PROGRAM BuildISO/$PROGRAM

cat > BuildISO/boot/grub/grub.cfg << EOF
set timeout="0"
insmod all_video
set gfxmode=auto
set gfxpayload=keep
menuentry "dOS" {
	multiboot2 /boot/dOS.kernel
	module2 /$PROGRAM
}
EOF
grub-mkrescue -o dOS.iso BuildISO

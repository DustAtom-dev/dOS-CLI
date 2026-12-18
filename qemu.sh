#!/bin/sh
set -e
. ./build.sh

QEMU_ARCH=$(./target-triplet-to-arch.sh $HOST)
QEMU_CMD="qemu-system-$QEMU_ARCH"

case "$1" in
	vnc)
		# Boot the kernel directly
		$QEMU_CMD -kernel "$SYSROOT/boot/dOS.kernel" \
			-initrd "$SYSROOT/usr/bin/${2:-shell}" \
			-vnc 127.0.0.1:1 -vga std
		;;
	*)
		. ./iso.sh
		$QEMU_CMD -cdrom dOS.iso -serial mon:stdio
		;;
esac

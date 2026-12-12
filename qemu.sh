#!/bin/sh
set -e
. ./iso.sh

QEMU_ARCH=$(./target-triplet-to-arch.sh $HOST)
QEMU_CMD="qemu-system-$QEMU_ARCH"

case "$1" in
	vnc)
		$QEMU_CMD -kernel BuildISO/boot/dOS.kernel -vnc 127.0.0.1:1 -vga std
		;;
	*)
		$QEMU_CMD -cdrom dOS.iso -serial mon:stdio
		;;
esac

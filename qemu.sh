#!/bin/sh
set -e
. ./build.sh

MODE="$1"
[ $# -gt 0 ] && shift

QEMU_ARCH=$(./target-triplet-to-arch.sh $HOST)
QEMU_CMD="qemu-system-$QEMU_ARCH"

case "$MODE" in
	vnc)
		# QEMU's -kernel option does not load Multiboot2 kernels
		. ./iso.sh "${1:-shell}"
		$QEMU_CMD -cdrom dOS.iso \
			-vnc 127.0.0.1:1 -vga std
		;;
	kvm)
		. ./iso.sh
		$QEMU_CMD -cdrom dOS.iso -serial mon:stdio \
			-enable-kvm -cpu host
		;;
	*)
		. ./iso.sh
		$QEMU_CMD -cdrom dOS.iso -serial mon:stdio
		;;
esac

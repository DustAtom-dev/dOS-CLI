#!/bin/sh
set -e
. ./build.sh

MODE="$1"
[ $# -gt 0 ] && shift

QEMU_ARCH=$(./target-triplet-to-arch.sh $HOST)
QEMU_CMD="qemu-system-$QEMU_ARCH"

case "$MODE" in
	vnc)
		# Boot the kernel directly
		$QEMU_CMD -kernel "$SYSROOT/boot/dOS.kernel" \
			-initrd "$SYSROOT/usr/bin/${1:-shell}" \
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

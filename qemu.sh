#!/bin/sh
set -e
. ./iso.sh
if [ "$1" = vnc ]; then
    qemu-system-$(./target-triplet-to-arch.sh $HOST) -kernel BuildISO/boot/dOS.kernel -vnc 127.0.0.1:1 -vga std
else
    qemu-system-$(./target-triplet-to-arch.sh $HOST) -cdrom dOS.iso
fi

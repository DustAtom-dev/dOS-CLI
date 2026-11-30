#!/bin/sh
set -e
. ./config.sh

for PROJECT in $PROJECTS; do
  (cd $PROJECT && $MAKE clean)
done

rm -rf SystemRoot
rm -rf BuildISO
rm -rf dOS.iso

#!/bin/bash
set -e

if [ -z "$QUARTUS_ROOTDIR" ]; then
    echo "----- QUARTUS_ROOTDIR is not set:"
    echo "----- export QUARTUS_ROOTDIR=/path/to/your/quartus/dir/---/quartus/"
    exit 1
fi

if [ -z "$PROJECT_ROOT" ]; then
    echo "----- PROJECT_ROOT is not set:"
    echo "----- export PROJECT_ROOT=/path/to/this/project/---/"
    exit 1
fi

export PATH="$QUARTUS_ROOTDIR/bin:$QUARTUS_ROOTDIR/sopc_builder/bin:$PATH"


echo "Preparing files HW..."
make QUARTUS_ROOTDIR=$QUARTUS_ROOTDIR -C $PROJECT_ROOT/hw all
echo "Preparing files SW..."
make -C $PROJECT_ROOT/sw all
echo "Creating SD image..."
IMAGE="$PROJECT_ROOT/sdcard.img"
SFP="$PROJECT_ROOT/sw/build/baremetal-with-spl.sfp"
PART_START=2048
PART_SECTORS=20480

if [ "$(wc -c < "$SFP")" -gt $((PART_SECTORS * 512)) ]; then
    echo "----- $SFP does not fit in the A2 partition ($((PART_SECTORS * 512)) bytes)"
    exit 1
fi

rm -f "$IMAGE"
truncate -s 20M "$IMAGE"
printf 'label: dos\nlabel-id: 0x0de0500c\nunit: sectors\nstart=%d, size=%d, type=a2\n' \
    "$PART_START" "$PART_SECTORS" | sfdisk -q "$IMAGE"
dd if="$SFP" of="$IMAGE" bs=512 seek="$PART_START" conv=notrunc status=none
echo "SD image: $IMAGE"

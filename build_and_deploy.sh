#!/bin/bash
# This script works on my machine, it probably won't on yours.
# It might even write files to the wrong disk, so check before running it

deploy() {
	echo 'Please connect your calculator...'

	while true
	do
		BDEV=$(ls /dev/disk/by-id/ | grep --color=never 'usb-CASIO_ColorGraph.*part')
		if [ $? -eq 0 ]
		then
			break
		fi
		sleep 0.3s
	done

	# Overwriting the previous executable sometimes doesn't work
	udisksctl mount --block-device "/dev/disk/by-id/$BDEV"
	rm /run/media/$USER/disk/prizmball.g3a
	cp ./bin/prizmball.g3a /run/media/$USER/disk/prizmball.g3a
	udisksctl unmount --block-device "/dev/disk/by-id/$BDEV"
	udisksctl power-off --block-device "/dev/disk/by-id/$BDEV"
}

make
if [ $? -ne 0 ]
then
	exit 1
fi
deploy


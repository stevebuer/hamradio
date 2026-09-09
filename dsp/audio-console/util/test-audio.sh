#!/bin/bash

# Test Alsa Devices

FILE=test.wav
SECONDS=30
RATE=8000

DEVICE="hw:2"

echo "***"
echo "*** DEVICE:" $DEVICE
echo "***"

case $1 in

	rec)
		# Signalink
		arecord -D $DEVICE -f S16_LE -r $RATE -c 1 -t wav -d $SECONDS $FILE
		;;

	list)
		arecord -l
		;;

	play)	
		# USB Headphone Dongle
		aplay -D $DEVICE $FILE
		;;

	param)
		# Codec Parameters
		arecord -D $DEVICE --dump-hw-params
		;;

	*)
		echo "usage: $0 list | rec"
		;;
esac

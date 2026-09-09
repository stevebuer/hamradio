# Alsa Test Program

* Card 1 is Lenovo Builtin
* Card 2 is USB Dongle
* Card 3 is Signalink USB

<pre>
**** List of CAPTURE Hardware Devices ****
card 1: PCH [HDA Intel PCH], device 0: ALC3232 Analog [ALC3232 Analog]
  Subdevices: 1/1
  Subdevice #0: subdevice #0
card 2: Device [Generic USB Audio Device], device 0: USB Audio [USB Audio]
  Subdevices: 1/1
  Subdevice #0: subdevice #0
card 3: CODEC [USB Audio CODEC], device 0: USB Audio [USB Audio]
  Subdevices: 1/1
  Subdevice #0: subdevice #0
</pre>

## Recording

The `audio-console` executable can capture and live-play audio while saving the
captured samples in a standard WAV file:

```bash
./audio-console --record capture.wav
```

Press `Ctrl+C` to finish the recording and finalize its WAV header. Optional
input and output device numbers can still follow the option:

```bash
./audio-console --record capture.wav 2 3
```

```bash
# Record Audio
arecord -D hw:2 -f S16_LE -r 8000 -c 1 -t wav -d 60 test.wav
```

## Playback

```bash
# Play Audio
aplay 

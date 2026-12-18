# Integer Goertzel

This directory contains a small, reusable integer Goertzel filter for detecting
the 1200 Hz and 2200 Hz tones used by AX.25. It uses 32-bit state and Q14
coefficients, so it has no floating-point or trigonometric dependency.

`goertzel-test` reads mono 16-bit PCM WAV files at 8000 Hz and reports the
detected tone for each 100-sample (12.5 ms) window.

Build and run:

```sh
make
./goertzel-test input.wav
```

The Python version uses the same integer recurrence and Q14 coefficients, with
comments showing each step of the math:

```sh
python3 goertzel_test.py input.wav
```

`goertzel.py` contains the reusable `IntegerGoertzel` class. `goertzel_test.py`
uses Python's standard-library `wave` module to read the input file.

The test program uses these Q14 coefficients:

- 1200 Hz: 19261
- 2200 Hz: -5126

The module accepts any Q14 coefficient. Calculate it as
`2*cos(2*pi*frequency/sample_rate) * 16384` on the host, then pass the rounded
integer to `goertzel_init`.

#!/usr/bin/env python3
"""Read an 8000 Hz mono PCM16 WAV and detect AX.25 tones."""

import argparse
import array
import sys
import wave

from goertzel import IntegerGoertzel


WINDOW_SAMPLES = 100
COEFF_1200_Q14 = 19261
COEFF_2200_Q14 = -5126
TONE_THRESHOLD = 100_000


def read_samples(path: str) -> list[int]:
    """Read signed 16-bit PCM samples from a mono 8000 Hz WAV file."""
    with wave.open(path, "rb") as wav_file:
        channels = wav_file.getnchannels()
        sample_width = wav_file.getsampwidth()
        sample_rate = wav_file.getframerate()
        frame_count = wav_file.getnframes()

        if channels != 1 or sample_width != 2 or sample_rate != 8000:
            raise ValueError(
                "expected mono 16-bit PCM at 8000 Hz "
                f"(got channels={channels}, bits={sample_width * 8}, "
                f"rate={sample_rate})"
            )

        frames = wav_file.readframes(frame_count)

    samples = array.array("h")
    samples.frombytes(frames)
    if sys.byteorder != "little":
        samples.byteswap()
    return samples.tolist()


def detect(samples: list[int]) -> None:
    """Print a tone decision for each complete 100-sample window."""
    for block, start in enumerate(range(0, len(samples) - WINDOW_SAMPLES + 1,
                                        WINDOW_SAMPLES)):
        tone_1200 = IntegerGoertzel(COEFF_1200_Q14)
        tone_2200 = IntegerGoertzel(COEFF_2200_Q14)

        for sample in samples[start:start + WINDOW_SAMPLES]:
            tone_1200.add(sample)
            tone_2200.add(sample)

        magnitude_1200 = tone_1200.magnitude()
        magnitude_2200 = tone_2200.magnitude()

        if (magnitude_1200 > TONE_THRESHOLD
                and magnitude_1200 > magnitude_2200 * 2):
            result = "MARK"
        elif (magnitude_2200 > TONE_THRESHOLD
              and magnitude_2200 > magnitude_1200 * 2):
            result = "SPACE"
        else:
            result = "NONE"

        print(f"{block}: {result} "
              f"({magnitude_1200}, {magnitude_2200})")


def main() -> int:
    parser = argparse.ArgumentParser(
        description="Detect 1200/2200 Hz AX.25 tones in a WAV file"
    )
    parser.add_argument("wav_file")
    args = parser.parse_args()

    try:
        samples = read_samples(args.wav_file)
    except (OSError, EOFError, wave.Error, ValueError) as error:
        parser.error(str(error))

    detect(samples)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())

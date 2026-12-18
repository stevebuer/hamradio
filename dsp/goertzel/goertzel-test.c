#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "goertzel.h"

#define WINDOW_SAMPLES 100
#define COEFF_1200_Q14 19261
#define COEFF_2200_Q14 -5126
#define TONE_THRESHOLD 100000

typedef struct {
    int32_t sample_rate;
    uint8_t *allocation;
    const uint8_t *data;
    size_t data_size;
} wav_file_t;

static uint16_t read_u16(const uint8_t *p)
{
    return (uint16_t)p[0] | (uint16_t)p[1] << 8;
}

static uint32_t read_u32(const uint8_t *p)
{
    return (uint32_t)p[0]
         | (uint32_t)p[1] << 8
         | (uint32_t)p[2] << 16
         | (uint32_t)p[3] << 24;
}

static int read_wav(const char *path, wav_file_t *wav)
{
    FILE *file;
    uint8_t *bytes;
    size_t file_size;
    size_t position;
    int have_format = 0;

    file = fopen(path, "rb");
    if (!file) {
        fprintf(stderr, "cannot open %s\n", path);
        return 0;
    }

    if (fseek(file, 0, SEEK_END) != 0
            || (file_size = (size_t)ftell(file)) == (size_t)-1
            || fseek(file, 0, SEEK_SET) != 0) {
        fprintf(stderr, "cannot read %s\n", path);
        fclose(file);
        return 0;
    }

    bytes = malloc(file_size);
    if (!bytes || fread(bytes, 1, file_size, file) != file_size) {
        fprintf(stderr, "cannot read %s\n", path);
        free(bytes);
        fclose(file);
        return 0;
    }
    fclose(file);

    if (file_size < 12
            || memcmp(bytes, "RIFF", 4) != 0
            || memcmp(bytes + 8, "WAVE", 4) != 0) {
        fprintf(stderr, "%s is not a RIFF/WAVE file\n", path);
        free(bytes);
        return 0;
    }

    wav->sample_rate = 0;
    wav->allocation = bytes;
    wav->data = NULL;
    wav->data_size = 0;

    position = 12;
    while (position + 8 <= file_size) {
        uint32_t chunk_size = read_u32(bytes + position + 4);
        size_t payload = position + 8;
        size_t next;

        if (chunk_size > file_size - payload) {
            break;
        }
        next = payload + chunk_size + (chunk_size & 1);
        if (next < payload || next > file_size) {
            break;
        }

        if (memcmp(bytes + position, "fmt ", 4) == 0 && chunk_size >= 16) {
            uint16_t format = read_u16(bytes + payload);
            uint16_t channels = read_u16(bytes + payload + 2);
            uint32_t sample_rate = read_u32(bytes + payload + 4);
            uint16_t bits = read_u16(bytes + payload + 14);

            if (format != 1 || channels != 1 || bits != 16) {
                fprintf(stderr, "%s is not mono 16-bit PCM\n", path);
                free(bytes);
                return 0;
            }
            wav->sample_rate = (int32_t)sample_rate;
            have_format = 1;
        } else if (memcmp(bytes + position, "data", 4) == 0) {
            wav->data = bytes + payload;
            wav->data_size = chunk_size;
        }

        position = next;
    }

    if (!have_format || wav->data == NULL || wav->data_size % 2 != 0) {
        fprintf(stderr, "%s has an incomplete or invalid WAV header\n", path);
        free(bytes);
        return 0;
    }
    if (wav->sample_rate != 8000) {
        fprintf(stderr, "%s must have an 8000 Hz sample rate\n", path);
        free(bytes);
        return 0;
    }

    return 1;
}

static int16_t read_sample(const uint8_t *data)
{
    uint16_t raw = read_u16(data);

    if (raw <= 0x7fff) {
        return (int16_t)raw;
    }
    return (int16_t)((int32_t)raw - 65536);
}

static void detect_wav(wav_file_t *wav)
{
    size_t sample_count = wav->data_size / 2;
    size_t block;

    for (block = 0; block + WINDOW_SAMPLES <= sample_count;
            block += WINDOW_SAMPLES) {
        goertzel_t tone_1200;
        goertzel_t tone_2200;
        int32_t magnitude_1200;
        int32_t magnitude_2200;
        size_t i;

        goertzel_init(&tone_1200, COEFF_1200_Q14);
        goertzel_init(&tone_2200, COEFF_2200_Q14);

        for (i = 0; i < WINDOW_SAMPLES; ++i) {
            int16_t sample = read_sample(wav->data + (block + i) * 2);
            goertzel_add(&tone_1200, sample);
            goertzel_add(&tone_2200, sample);
        }

        magnitude_1200 = goertzel_magnitude(&tone_1200);
        magnitude_2200 = goertzel_magnitude(&tone_2200);

        if (magnitude_1200 > TONE_THRESHOLD
                && magnitude_1200 > magnitude_2200 * 2) {
            printf("%" PRIuMAX ": MARK (%" PRId32 ", %" PRId32 ")\n",
                    (uintmax_t)block / WINDOW_SAMPLES,
                    magnitude_1200, magnitude_2200);
        } else if (magnitude_2200 > TONE_THRESHOLD
                && magnitude_2200 > magnitude_1200 * 2) {
            printf("%" PRIuMAX ": SPACE (%" PRId32 ", %" PRId32 ")\n",
                    (uintmax_t)block / WINDOW_SAMPLES,
                    magnitude_1200, magnitude_2200);
        } else {
            printf("%" PRIuMAX ": NONE (%" PRId32 ", %" PRId32 ")\n",
                    (uintmax_t)block / WINDOW_SAMPLES,
                    magnitude_1200, magnitude_2200);
        }
    }
}

int main(int argc, char **argv)
{
    wav_file_t wav;

    if (argc != 2) {
        fprintf(stderr, "usage: %s input.wav\n", argv[0]);
        return 2;
    }

    if (!read_wav(argv[1], &wav)) {
        return 1;
    }

    detect_wav(&wav);
    free(wav.allocation);
    return 0;
}

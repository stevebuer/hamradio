#ifndef GOERTZEL_H
#define GOERTZEL_H

#include <stdint.h>

typedef struct {
    int32_t s1;
    int32_t s2;
    int16_t coefficient_q14;
} goertzel_t;

/*
 * coefficient_q14 is 2*cos(2*pi*frequency/sample_rate) * 16384.
 * The caller supplies it because this module intentionally has no floating
 * point or trig functions.
 */
void goertzel_init(goertzel_t *filter, int16_t coefficient_q14);

/* Adds one signed 16-bit PCM sample. Samples are scaled by 256 internally. */
void goertzel_add(goertzel_t *filter, int16_t sample);

/* Returns an unnormalized magnitude squared for the samples added so far. */
int32_t goertzel_magnitude(const goertzel_t *filter);

#endif

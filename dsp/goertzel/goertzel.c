#include "goertzel.h"

void goertzel_init(goertzel_t *filter, int16_t coefficient_q14)
{
    filter->s1 = 0;
    filter->s2 = 0;
    filter->coefficient_q14 = coefficient_q14;
}

void goertzel_add(goertzel_t *filter, int16_t sample)
{
    int32_t s0;
    int32_t scaled_sample = sample >> 8;

    s0 = scaled_sample
       + ((int32_t)filter->coefficient_q14 * filter->s1 >> 14)
       - filter->s2;

    filter->s2 = filter->s1;
    filter->s1 = s0;
}

int32_t goertzel_magnitude(const goertzel_t *filter)
{
    int32_t q1 = filter->s1;
    int32_t q2 = filter->s2;
    int32_t product = (int32_t)filter->coefficient_q14 * q1 >> 14;

    return q1 * q1 + q2 * q2 - product * q2;
}

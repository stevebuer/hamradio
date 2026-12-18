"""A small integer Goertzel filter for studying the algorithm."""


class IntegerGoertzel:
    """Track one frequency using the same Q14 math as the C module."""

    def __init__(self, coefficient_q14: int) -> None:
        # s1 is the most recent recurrence value and s2 is the previous one.
        self.s1 = 0
        self.s2 = 0
        self.coefficient_q14 = coefficient_q14

    def add(self, sample: int) -> None:
        """Add one signed 16-bit PCM sample."""
        # Scaling by 256 keeps the recurrence values small enough for a Cortex M0.
        scaled_sample = sample >> 8

        # s0 = x[n] + coefficient*s1/16384 - s2
        # The >> 14 performs the Q14 multiplication and division.
        s0 = (
            scaled_sample
            + (self.coefficient_q14 * self.s1 >> 14)
            - self.s2
        )

        self.s2 = self.s1
        self.s1 = s0

    def magnitude(self) -> int:
        """Return the unnormalized magnitude squared."""
        # This is the Goertzel magnitude formula evaluated after the final sample.
        coefficient_times_s1 = self.coefficient_q14 * self.s1 >> 14
        return (
            self.s1 * self.s1
            + self.s2 * self.s2
            - coefficient_times_s1 * self.s2
        )

Nice, the TMS320C6000 series (C6x DSP) is a great platform to start with — that tutorial should walk you through a lot of the DSP-specific quirks. Here's a basic Hello World to get you oriented:

```c
#include <stdio.h>

void main(void)
{
    printf("Hello World!\n");

    /* Some C6000 tutorials/boards expect an infinite loop
       so the program doesn't exit and the CIO buffer flushes */
    while(1);
}
```

A few things worth knowing since this is DSP-land, not a normal PC compile:

**How it actually runs**
- You'll build this in Code Composer Studio (CCS) as a CCS Project targeting your specific C6000 device (C6713, C6416, C6748, etc. — check your board).
- `printf` on an embedded DSP doesn't go to a terminal directly. It uses **CIO (C I/O)**, which routes through JTAG to the CCS console. So you need to open the CCS console window and make sure "CIO" or "stdout" is connected, or you won't see anything even if the code runs fine.
- The `while(1);` at the end keeps the program alive so CCS doesn't tear down the target and lose the buffered output before it flushes.

**Typical project setup steps**
1. Create new CCS project, select your exact device variant.
2. Add this file as `main.c`.
3. Build (this generates a `.out` file).
4. Load the `.out` onto the target (simulator or actual DSP board) via Debug.
5. Run, then check the CCS **stdout/console** view for the output.

**One gotcha specific to older C6000 tutorials**
Some older textbooks (this sounds like it could be one) still show `void main()` with no return type issues, or use `printf` without linking `rts6700.lib` / the appropriate runtime support library for your device family — if you get link errors about missing `_printf` or C-runtime symbols, that's almost always a missing or mismatched RTS library for your target device.

If you let me know which specific chip your tutorial/board targets (e.g. C6713 DSK, C6416, C6748), I can tailor the linker command file and project settings notes — those details differ enough between C62x/C67x/C64x that it's worth getting right from the start.

# Test TMS320 Toolchain

## Notes

1. printf on an embedded DSP doesn't go to a terminal directly. It uses CIO (C I/O), which routes through JTAG to the CCS console. 
So you need to open the CCS console window and make sure "CIO" or "stdout" is connected, or you won't see anything even if the code runs fine.

2. The while(1); at the end keeps the program alive so CCS doesn't tear down the target and lose the buffered output before it flushes.

# Section 01 submission — Emmanuel Dominic Noel

| Exercise | Work |
| --- | --- |
| 1, 2, and 3 | [C exercises](exercise1.c) covering Hello World, a pointer swap, FizzBuzz from two ranges, and descending sort with `qsort`. |
| 1.1 | [Matrix transpose](matrix-transpose.md) with clear row offsets and allocation failure handling. |
| 4 | [Blinky](blinky/Core/Src/main.c) drives LD2 on PA5 high for 500 ms and low for 500 ms. |
| Final project | Fixed-capacity integer circular buffer with FIFO, wraparound, overwrite, a Makefile, a test harness, and seven commits. The live submodule and GitHub Actions workflow are pending publication. |

## Local checks

The C exercises and circular buffer demo passed with address and undefined behavior sanitizers. The matrix example passed a rectangular transpose test and an allocation failure check. The Blinky source compiled to an ARM object with Clang. Flashing and checking LD2 still require a NUCLEO-F030R8 board.

Prepared with ChatGPT assistance.

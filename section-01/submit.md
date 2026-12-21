# Section 01 submission — Emmanuel Dominic Noel

| Exercise | Work |
| --- | --- |
| 1, 2, and 3 | [C exercises](exercise1.c) covering Hello World, a pointer swap, both FizzBuzz ranges, and descending sort with `qsort`. |
| 1.1 | [Matrix transpose](matrix-transpose.md) with clear row offsets and allocation failure handling. |
| 4 | [Blinky](blinky/Core/Src/main.c) drives LD2 on PA5 high for 500 ms and low for 500 ms. |
| Final project | [Circular buffer](circular-buffer) with FIFO, wraparound, overwrite and assertions. |

## Build from the repository root

```sh
git submodule update --init --recursive
make -C section-01/circular-buffer clean
make -C section-01/circular-buffer run
gcc -std=c11 -Wall -Wextra -Werror section-01/exercise1.c -o /tmp/exercise1
/tmp/exercise1
make -C section-01/blinky
```

The submodule pins commit `5920617` on the [seven-commit project branch](https://github.com/emmanueldominicnoel1-dotcom/embedded-onboarding/commits/section-01-circular-buffer/). The [Ubuntu workflow](../.github/workflows/build.yml) builds the exercises, the circular buffer and the firmware. Blinky requires Arm GCC. Physical LD2 testing is pending.

Prepared with ChatGPT assistance.

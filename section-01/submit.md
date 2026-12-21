# Section 01 submission — Emmanuel Dominic Noel

| Exercise | Work |
| --- | --- |
| 1, 2, and 3 | [C exercises](exercise1.c) covering Hello World, a pointer swap, both FizzBuzz ranges, and descending sort with `qsort`. |
| 1.1 | [Matrix transpose](matrix-transpose.md) with clear row offsets and allocation failure handling. |
| 4 | [Blinky](blinky/Core/Src/main.c) drives LD2 on PA5 high for 500 ms and low for 500 ms. |
| Final project | [Circular buffer Git bundle](circular-buffer.bundle.b64.txt) with the C implementation, Makefile, assertions, README, and seven project commits. |

## Review the circular buffer

From a clone of this fork with the latest `main` checked out, run:

```sh
openssl base64 -d -in section-01/circular-buffer.bundle.b64.txt -out /tmp/section-01.bundle
git fetch /tmp/section-01.bundle section-01-work:section-01-review section-01-circular-buffer:section-01-circular-buffer
git switch section-01-review
git -c protocol.file.allow=always -c submodule.section-01/circular-buffer.url="$PWD" submodule update --init
make -C section-01/circular-buffer clean
make -C section-01/circular-buffer
make -C section-01/circular-buffer run
```

The bundle includes the submodule link and GitHub Actions workflow. The [Ubuntu workflow](../.github/workflows/build.yml) on `main` verifies the pinned archive when the submodule is unavailable. Publishing the submodule on `main` is still pending.

## Verification

The C exercises and circular buffer demo passed with address and undefined behavior sanitizers. The matrix example passed a rectangular transpose test and an allocation failure check. Arm GCC compiled and linked Blinky for the STM32F030R8. The Ubuntu workflow also passed the circular buffer checks and all eight firmware builds. Flashing and checking LD2 still require a NUCLEO-F030R8 board.

Prepared with ChatGPT assistance.

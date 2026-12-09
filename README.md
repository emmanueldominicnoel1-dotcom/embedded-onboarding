# Circular Buffer Library

A fixed-capacity FIFO queue for integers. The caller supplies the array, so the
library performs no heap allocation. The head tracks the next write, the tail
tracks the oldest queued value, and the count distinguishes full from empty
when the indices coincide. Both indices wrap to zero at the end of the array.
Queue operations take constant time.

## Build and run

```sh
make
make run
make clean
```

The demonstration fills a ring with 10, 20, and 30, pops 10, and pushes 40 into
the vacated slot. It then prints 20, 30, and 40 in that order. Assertions also
cover full and empty behavior, overwrite, invalid initialization, and a
one-slot ring.

## Layout

Generated with `tree -a --noreport -I '.git|build'`.

```text
.
├── .github
│   └── workflows
│       └── build.yml
├── .gitignore
├── README.md
├── inc
│   ├── circular_buffer.h
│   └── main.h
├── makefile
└── src
    ├── circular_buffer.c
    └── main.c
```

- `src/circular_buffer.c` and `inc/circular_buffer.h` implement and expose
  the ring API and state.
- `src/main.c` and `inc/main.h` provide the runnable demonstration and
  assert the queue's behavior.
- `makefile` builds the demo and keeps generated files in `build/`.
- `.github/workflows/build.yml` runs a clean build and the demo on Ubuntu.

## Use the library

```c
int storage[8];
CircularBuffer buffer;
int oldest;

if (cb_init(&buffer, storage, 8) && cb_push(&buffer, 42)) {
    if (cb_pop(&buffer, &oldest)) {
        /* oldest contains 42 here. */
    }
}
```

| Function | Result |
| --- | --- |
| `cb_init` | Starts with an empty ring backed by the caller's array. Rejects zero capacity and null pointers. |
| `cb_push` | Appends a value. Returns false when the ring is full. |
| `cb_peek` | Copies the oldest queued value to the output. Returns false for an empty ring or null output pointer. |
| `cb_pop` | Copies and removes the oldest queued value. Reports failure in the same cases as `cb_peek`. |
| `cb_is_empty` and `cb_is_full` | Report the ring state. |
| `cb_push_overwrite` | Appends a value and reports whether it discarded the oldest queued value. |

Keep the storage alive while the ring uses it. Use the API to update the
state and keep queue access serialized across threads or interrupts.

[Circular buffer background](https://www.kernel.org/doc/html/latest/core-api/circular-buffers.html)

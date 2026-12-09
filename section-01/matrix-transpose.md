# Exercise 1.1 — Matrix transpose

The original formula correctly maps input element `(row, col)` to output element `(col, row)`. Name the row offsets and use the destination's column count to compute its row stride. Return a status for invalid input or allocation failure.

This version uses the reading's `matrix_t` with integer dimensions and a `float *data` field. It assumes `create_matrix(rows, cols)` sets `data` to null on failure. The caller provides an output object with no owned allocation and takes ownership of the result on success. The output stays untouched on failure.

```c
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

bool matrix_transpose(const matrix_t *source, matrix_t *result)
{
    if (source == NULL || result == NULL || source == result ||
        source->data == NULL || source->rows <= 0 || source->cols <= 0) {
        return false;
    }

    const size_t rows = (size_t)source->rows;
    const size_t cols = (size_t)source->cols;
    if (rows > SIZE_MAX / sizeof *source->data / cols) {
        return false;
    }

    matrix_t transposed = create_matrix(source->cols, source->rows);
    if (transposed.data == NULL) {
        return false;
    }

    const size_t output_cols = (size_t)transposed.cols;
    for (size_t row = 0; row < rows; ++row) {
        const size_t input_row_offset = row * cols;
        for (size_t col = 0; col < cols; ++col) {
            const size_t output_row_offset = col * output_cols;
            transposed.data[output_row_offset + row] =
                source->data[input_row_offset + col];
        }
    }

    *result = transposed;
    return true;
}
```

For example, rows `[1, 2, 3]` and `[4, 5, 6]` become `[1, 4]`, `[2, 5]`, and `[3, 6]`. The inner loop reads consecutive source elements and writes to different destination rows. The algorithm visits every element once. For large matrices, a blocked version could improve cache locality.

[Section 01 reading](README.md#6-functions)

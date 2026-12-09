#include "main.h"

#include "circular_buffer.h"

#include <stdio.h>
#include <stdlib.h>

/*
 * Demonstrate initializing a ring over a fixed-size local array.
 */
int main(void)
{
    int storage[3];
    CircularBuffer buffer;

    if (!cb_init(&buffer, storage, sizeof storage / sizeof *storage)) {
        return EXIT_FAILURE;
    }

    printf("New ring is %s.\n", cb_is_empty(&buffer) ? "empty" : "nonempty");
    return EXIT_SUCCESS;
}

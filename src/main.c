#include "main.h"

#include "circular_buffer.h"

/* Keep the demo's assertions active in release builds. */
#undef NDEBUG
#include <assert.h>
#include <stdio.h>

/*
 * Show the indices and item count after filling or wrapping the ring.
 */
static void print_state(const char *label, const CircularBuffer *buffer)
{
    printf("%s: head=%zu tail=%zu count=%zu\n",
           label, buffer->head, buffer->tail, buffer->count);
}

/*
 * Demonstrate FIFO order, full and empty checks, and reuse of the first slot.
 */
static void demonstrate_fifo(void)
{
    int storage[3];
    CircularBuffer buffer;
    int value = 0;

    assert(cb_init(&buffer, storage, sizeof storage / sizeof *storage));
    assert(cb_is_empty(&buffer));
    assert(!cb_is_full(&buffer));
    print_state("Initialized", &buffer);

    assert(cb_push(&buffer, 10));
    assert(cb_push(&buffer, 20));
    assert(cb_push(&buffer, 30));
    assert(cb_is_full(&buffer));
    assert(!cb_push(&buffer, 99));
    print_state("Full after pushing 10, 20, 30", &buffer);

    assert(cb_peek(&buffer, &value) && value == 10);
    assert(cb_is_full(&buffer));
    assert(cb_pop(&buffer, &value) && value == 10);
    printf("Popped: %d\n", value);

    assert(cb_push(&buffer, 40));
    assert(cb_is_full(&buffer));
    print_state("Full after reusing the first slot for 40", &buffer);

    assert(cb_pop(&buffer, &value) && value == 20);
    printf("Popped: %d\n", value);
    assert(cb_pop(&buffer, &value) && value == 30);
    printf("Popped: %d\n", value);
    assert(cb_pop(&buffer, &value) && value == 40);
    printf("Popped: %d\n", value);
    assert(cb_is_empty(&buffer));
    assert(!cb_peek(&buffer, &value) && value == 40);
    assert(!cb_pop(&buffer, &value) && value == 40);
    print_state("Drained", &buffer);
}

/*
 * Verify that overwriting discards exactly one value and preserves FIFO order
 * for the values left in the ring. Exercise a capacity other than one or three.
 */
static void check_overwrite(void)
{
    int storage[2];
    CircularBuffer buffer;
    int value = 0;

    assert(cb_init(&buffer, storage, sizeof storage / sizeof *storage));
    assert(!cb_push_overwrite(&buffer, 50));
    assert(!cb_push_overwrite(&buffer, 60));
    assert(cb_push_overwrite(&buffer, 70));
    assert(cb_is_full(&buffer));
    assert(cb_pop(&buffer, &value) && value == 60);
    assert(cb_pop(&buffer, &value) && value == 70);
    assert(cb_is_empty(&buffer));
    puts("Overwrite dropped 50 and retained 60, 70.");
}

/*
 * Check input validation and cycle the smallest possible buffer through
 * empty, full, overwritten, and empty again.
 */
static void check_single_slot(void)
{
    int storage[1];
    CircularBuffer buffer;
    int value = 0;

    assert(!cb_init(NULL, storage, 1));
    assert(!cb_init(&buffer, NULL, 1));
    assert(!cb_init(&buffer, storage, 0));
    assert(cb_init(&buffer, storage, 1));
    assert(cb_push(&buffer, -1));
    assert(cb_is_full(&buffer));
    assert(!cb_push(&buffer, 0));
    assert(!cb_peek(&buffer, NULL));
    assert(!cb_pop(&buffer, NULL));
    assert(cb_pop(&buffer, &value) && value == -1);
    assert(cb_is_empty(&buffer));

    assert(!cb_push_overwrite(&buffer, -1));
    assert(cb_push_overwrite(&buffer, 0));
    assert(cb_pop(&buffer, &value) && value == 0);
    assert(cb_is_empty(&buffer));
}

/*
 * Run the visual demonstration and the remaining ring buffer assertions.
 */
int main(void)
{
    demonstrate_fifo();
    check_overwrite();
    check_single_slot();
    puts("All circular buffer checks passed.");
    return 0;
}

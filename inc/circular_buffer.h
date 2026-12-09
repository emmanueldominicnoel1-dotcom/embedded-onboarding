#ifndef CIRCULAR_BUFFER_H
#define CIRCULAR_BUFFER_H

#include <stdbool.h>
#include <stddef.h>

typedef struct {
    int *storage;
    size_t capacity;
    size_t head;
    size_t tail;
    size_t count;
} CircularBuffer;

/*
 * Attach an array of at least capacity elements, initially empty. The caller
 * keeps the storage alive and uses the buffer operations to change its state.
 * A null argument or zero capacity returns false without changing the buffer.
 */
bool cb_init(CircularBuffer *buffer, int *storage, size_t capacity);

/*
 * Report whether an initialized buffer contains zero items.
 */
bool cb_is_empty(const CircularBuffer *buffer);

/*
 * Report whether an initialized buffer has reached capacity.
 */
bool cb_is_full(const CircularBuffer *buffer);

/*
 * Append a value. Return false without changing the ring when it is full.
 */
bool cb_push(CircularBuffer *buffer, int value);

#endif

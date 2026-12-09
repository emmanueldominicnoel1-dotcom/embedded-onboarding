#include "circular_buffer.h"

/*
 * Reset the ring indices and retain the caller's array for later writes.
 */
bool cb_init(CircularBuffer *buffer, int *storage, size_t capacity)
{
    if (buffer == NULL || storage == NULL || capacity == 0) {
        return false;
    }

    *buffer = (CircularBuffer){ .storage = storage, .capacity = capacity };
    return true;
}

/*
 * The item count distinguishes an empty ring from a full one when the
 * two indices coincide.
 */
bool cb_is_empty(const CircularBuffer *buffer)
{
    return buffer->count == 0;
}

/*
 * Advance an index and wrap it to the first slot after the last slot.
 */
static size_t next_index(size_t index, size_t capacity)
{
    return (index + 1 == capacity) ? 0 : index + 1;
}

/*
 * Every array slot is usable, so the count reaches capacity when full.
 */
bool cb_is_full(const CircularBuffer *buffer)
{
    return buffer->count == buffer->capacity;
}

/*
 * Write at the head and move it to the next insertion slot.
 */
bool cb_push(CircularBuffer *buffer, int value)
{
    if (cb_is_full(buffer)) {
        return false;
    }

    buffer->storage[buffer->head] = value;
    buffer->head = next_index(buffer->head, buffer->capacity);
    ++buffer->count;
    return true;
}

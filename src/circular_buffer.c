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

/*
 * Read at the tail, which always identifies the oldest queued value.
 */
bool cb_peek(const CircularBuffer *buffer, int *value)
{
    if (value == NULL || cb_is_empty(buffer)) {
        return false;
    }

    *value = buffer->storage[buffer->tail];
    return true;
}

/*
 * Read the oldest value, then release its slot for reuse on a later push.
 */
bool cb_pop(CircularBuffer *buffer, int *value)
{
    if (!cb_peek(buffer, value)) {
        return false;
    }

    buffer->tail = next_index(buffer->tail, buffer->capacity);
    --buffer->count;
    return true;
}

/*
 * On a full ring, free the oldest slot before using the normal push path.
 */
bool cb_push_overwrite(CircularBuffer *buffer, int value)
{
    const bool dropped_oldest = cb_is_full(buffer);
    if (dropped_oldest) {
        buffer->tail = next_index(buffer->tail, buffer->capacity);
        --buffer->count;
    }

    cb_push(buffer, value);
    return dropped_oldest;
}

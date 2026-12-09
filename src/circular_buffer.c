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

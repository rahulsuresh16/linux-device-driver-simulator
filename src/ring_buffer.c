#include "ring_buffer.h"

void ring_buffer_init(RingBuffer *buffer)
{
    buffer->head = 0;
    buffer->tail = 0;
    buffer->count = 0;
}

int ring_buffer_write(
    RingBuffer *buffer,
    int value
)
{
    if (ring_buffer_is_full(buffer))
    {
        return -1;
    }

    buffer->data[buffer->head] = value;

    buffer->head =
        (buffer->head + 1) %
        RING_BUFFER_SIZE;

    buffer->count++;

    return 0;
}

int ring_buffer_read(
    RingBuffer *buffer,
    int *value
)
{
    if (ring_buffer_is_empty(buffer))
    {
        return -1;
    }

    *value = buffer->data[buffer->tail];

    buffer->tail =
        (buffer->tail + 1) %
        RING_BUFFER_SIZE;

    buffer->count--;

    return 0;
}

int ring_buffer_is_empty(
    RingBuffer *buffer
)
{
    return buffer->count == 0;
}

int ring_buffer_is_full(
    RingBuffer *buffer
)
{
    return buffer->count == RING_BUFFER_SIZE;
}
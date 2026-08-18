#ifndef RING_BUFFER_H
#define RING_BUFFER_H

#define RING_BUFFER_SIZE 16

typedef struct
{
    int data[RING_BUFFER_SIZE];

    int head;
    int tail;
    int count;

} RingBuffer;

void ring_buffer_init(RingBuffer *buffer);

int ring_buffer_write(
    RingBuffer *buffer,
    int value
);

int ring_buffer_read(
    RingBuffer *buffer,
    int *value
);

int ring_buffer_is_empty(
    RingBuffer *buffer
);

int ring_buffer_is_full(
    RingBuffer *buffer
);

#endif
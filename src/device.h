#ifndef DEVICE_H
#define DEVICE_H

#include <pthread.h>

#include "ring_buffer.h"

#define DEVICE_NAME "telemetry"

typedef struct
{
    RingBuffer buffer;

    pthread_mutex_t lock;

    int is_open;

    unsigned long read_count;
    unsigned long write_count;
    unsigned long dropped_count;

} Device;
typedef enum
{
    DEVICE_IOCTL_GET_STATUS = 1,
    DEVICE_IOCTL_GET_STATS,
    DEVICE_IOCTL_RESET

} DeviceIoctlCommand;
typedef enum
{
    DEVICE_OK = 0,
    DEVICE_ERROR = -1,
    DEVICE_BUSY = -2,
    DEVICE_EMPTY = -3,
    DEVICE_FULL = -4

} DeviceStatus;

void device_init(Device *device);

DeviceStatus device_open(Device *device);

DeviceStatus device_close(Device *device);

DeviceStatus device_write(
    Device *device,
    int value
);

DeviceStatus device_read(
    Device *device,
    int *value
);

void device_get_stats(
    Device *device
);

void device_reset(
    Device *device
);
DeviceStatus device_ioctl(
    Device *device,
    DeviceIoctlCommand command
);

#endif
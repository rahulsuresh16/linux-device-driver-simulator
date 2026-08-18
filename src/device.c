#include <stdio.h>
#include <string.h>
#include <pthread.h>

#include "device.h"


/* --------------------------------------------------
 * Initialize Device
 * -------------------------------------------------- */

void device_init(Device *device)
{
    ring_buffer_init(&device->buffer);

    pthread_mutex_init(
        &device->lock,
        NULL
    );

    device->is_open = 0;

    device->read_count = 0;
    device->write_count = 0;
    device->dropped_count = 0;

    printf(
        "[DRIVER] Device initialized: %s\n",
        DEVICE_NAME
    );
}


/* --------------------------------------------------
 * Open Device
 * -------------------------------------------------- */

DeviceStatus device_open(Device *device)
{
    pthread_mutex_lock(&device->lock);

    if (device->is_open)
    {
        pthread_mutex_unlock(&device->lock);

        printf(
            "[DRIVER] Device is already open\n"
        );

        return DEVICE_BUSY;
    }

    device->is_open = 1;

    pthread_mutex_unlock(&device->lock);

    printf(
        "[DRIVER] Device opened successfully\n"
    );

    return DEVICE_OK;
}


/* --------------------------------------------------
 * Close Device
 * -------------------------------------------------- */

DeviceStatus device_close(Device *device)
{
    pthread_mutex_lock(&device->lock);

    if (!device->is_open)
    {
        pthread_mutex_unlock(&device->lock);

        printf(
            "[DRIVER] Device is not open\n"
        );

        return DEVICE_ERROR;
    }

    device->is_open = 0;

    pthread_mutex_unlock(&device->lock);

    printf(
        "[DRIVER] Device closed\n"
    );

    return DEVICE_OK;
}


/* --------------------------------------------------
 * Write Data
 * -------------------------------------------------- */

DeviceStatus device_write(
    Device *device,
    int value
)
{
    pthread_mutex_lock(&device->lock);

    if (!device->is_open)
    {
        pthread_mutex_unlock(&device->lock);

        return DEVICE_ERROR;
    }

    if (ring_buffer_write(
            &device->buffer,
            value) != 0)
    {
        device->dropped_count++;

        pthread_mutex_unlock(&device->lock);

        printf(
            "[DRIVER] Buffer full - data dropped: %d\n",
            value
        );

        return DEVICE_FULL;
    }

    device->write_count++;

    pthread_mutex_unlock(&device->lock);

    return DEVICE_OK;
}


/* --------------------------------------------------
 * Read Data
 * -------------------------------------------------- */

DeviceStatus device_read(
    Device *device,
    int *value
)
{
    pthread_mutex_lock(&device->lock);

    if (!device->is_open)
    {
        pthread_mutex_unlock(&device->lock);

        return DEVICE_ERROR;
    }

    if (ring_buffer_read(
            &device->buffer,
            value) != 0)
    {
        pthread_mutex_unlock(&device->lock);

        return DEVICE_EMPTY;
    }

    device->read_count++;

    pthread_mutex_unlock(&device->lock);

    return DEVICE_OK;
}


/* --------------------------------------------------
 * Display Statistics
 * -------------------------------------------------- */

void device_get_stats(Device *device)
{
    pthread_mutex_lock(&device->lock);

    printf(
        "\n========================================\n"
    );

    printf(
        "        DEVICE DRIVER STATS\n"
    );

    printf(
        "========================================\n"
    );

    printf(
        "Device Name       : %s\n",
        DEVICE_NAME
    );

    printf(
        "Device Status     : %s\n",
        device->is_open ? "OPEN" : "CLOSED"
    );

    printf(
        "Writes            : %lu\n",
        device->write_count
    );

    printf(
        "Reads             : %lu\n",
        device->read_count
    );

    printf(
        "Dropped Data      : %lu\n",
        device->dropped_count
    );

    printf(
        "Buffer Usage      : %d / %d\n",
        device->buffer.count,
        RING_BUFFER_SIZE
    );

    printf(
        "========================================\n"
    );

    pthread_mutex_unlock(&device->lock);
}


/* --------------------------------------------------
 * Reset Device
 * -------------------------------------------------- */

void device_reset(Device *device)
{
    pthread_mutex_lock(&device->lock);

    ring_buffer_init(
        &device->buffer
    );

    device->read_count = 0;
    device->write_count = 0;
    device->dropped_count = 0;

    pthread_mutex_unlock(&device->lock);

    printf(
        "[DRIVER] Device reset successfully\n"
    );
}


/* --------------------------------------------------
 * IOCTL Simulation
 * -------------------------------------------------- */

DeviceStatus device_ioctl(
    Device *device,
    DeviceIoctlCommand command
)
{
    switch (command)
    {
        case DEVICE_IOCTL_GET_STATUS:

            pthread_mutex_lock(
                &device->lock
            );

            printf(
                "[IOCTL] Device status: %s\n",
                device->is_open
                    ? "OPEN"
                    : "CLOSED"
            );

            pthread_mutex_unlock(
                &device->lock
            );

            return DEVICE_OK;


        case DEVICE_IOCTL_GET_STATS:

            device_get_stats(device);

            return DEVICE_OK;


        case DEVICE_IOCTL_RESET:

            device_reset(device);

            return DEVICE_OK;


        default:

            printf(
                "[IOCTL] Unknown command: %d\n",
                command
            );

            return DEVICE_ERROR;
    }
}
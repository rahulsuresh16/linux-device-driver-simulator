#define _DEFAULT_SOURCE

#include <stdio.h>
#include <pthread.h>
#include <unistd.h>

#include "device.h"

static Device telemetry_device;


/* --------------------------------------------------
 * Sensor Thread
 * -------------------------------------------------- */

void *sensor_thread(void *arg)
{
    (void)arg;

    for (int i = 1; i <= 20; i++)
    {
        int temperature = 25 + i;

        DeviceStatus status =
            device_write(
                &telemetry_device,
                temperature
            );

        if (status == DEVICE_OK)
        {
            printf(
                "[SENSOR] Temperature written: %d C\n",
                temperature
            );
        }
        else
        {
            printf(
                "[SENSOR] Failed to write: %d C\n",
                temperature
            );
        }

        usleep(100000);
    }

    return NULL;
}


/* --------------------------------------------------
 * Reader Thread
 * -------------------------------------------------- */

void *reader_thread(void *arg)
{
    (void)arg;

    for (int i = 0; i < 20; i++)
    {
        int temperature;

        DeviceStatus status =
            device_read(
                &telemetry_device,
                &temperature
            );

        if (status == DEVICE_OK)
        {
            printf(
                "[READER] Temperature read: %d C\n",
                temperature
            );
        }
        else if (status == DEVICE_EMPTY)
        {
            printf(
                "[READER] Buffer empty\n"
            );
        }

        usleep(150000);
    }

    return NULL;
}


/* --------------------------------------------------
 * Buffer Full Test
 * -------------------------------------------------- */

void buffer_full_test(void)
{
    printf(
        "\n========================================\n"
    );

    printf(
        "          BUFFER FULL TEST\n"
    );

    printf(
        "========================================\n"
    );

    printf(
        "[TEST] Filling device buffer...\n\n"
    );

    /*
     * Fill all 16 buffer positions.
     */

    for (int i = 0; i < RING_BUFFER_SIZE; i++)
    {
        int value = 100 + i;

        DeviceStatus status =
            device_write(
                &telemetry_device,
                value
            );

        if (status == DEVICE_OK)
        {
            printf(
                "[TEST] Write successful: %d\n",
                value
            );
        }
        else
        {
            printf(
                "[TEST] Write failed: %d\n",
                value
            );
        }
    }

    /*
     * Attempt one additional write.
     */

    printf(
        "\n[TEST] Attempting write beyond buffer capacity...\n"
    );

    DeviceStatus status =
        device_write(
            &telemetry_device,
            999
        );

    if (status == DEVICE_FULL)
    {
        printf(
            "[TEST] BUFFER FULL detected successfully!\n"
        );
    }
    else
    {
        printf(
            "[TEST] ERROR: Buffer overflow was not detected!\n"
        );
    }
}


/* --------------------------------------------------
 * Main
 * -------------------------------------------------- */

int main(void)
{
    pthread_t sensor;
    pthread_t reader;


    printf(
        "========================================\n"
    );

    printf(
        "     LINUX DEVICE DRIVER SIMULATOR\n"
    );

    printf(
        "========================================\n\n"
    );


    /* Initialize device */

    device_init(
        &telemetry_device
    );


    /* Open device */

    if (device_open(
            &telemetry_device) != DEVICE_OK)
    {
        printf(
            "Failed to open device\n"
        );

        return 1;
    }


    printf(
        "\nStarting sensor and reader threads...\n\n"
    );


    /* Create sensor thread */

    if (pthread_create(
            &sensor,
            NULL,
            sensor_thread,
            NULL) != 0)
    {
        printf(
            "Failed to create sensor thread\n"
        );

        return 1;
    }


    /* Create reader thread */

    if (pthread_create(
            &reader,
            NULL,
            reader_thread,
            NULL) != 0)
    {
        printf(
            "Failed to create reader thread\n"
        );

        return 1;
    }


    /* Wait for threads */

    pthread_join(
        sensor,
        NULL
    );

    pthread_join(
        reader,
        NULL
    );


    printf(
        "\nThreads completed.\n"
    );


    /* ------------------------------------------
     * IOCTL: GET STATUS
     * ------------------------------------------ */

    printf(
        "\n[USER] Sending IOCTL: GET_STATUS\n"
    );

    device_ioctl(
        &telemetry_device,
        DEVICE_IOCTL_GET_STATUS
    );


    /* ------------------------------------------
     * Buffer Full Test
     * ------------------------------------------ */

    buffer_full_test();


    /* ------------------------------------------
     * IOCTL: GET STATS
     * ------------------------------------------ */

    printf(
        "\n[USER] Sending IOCTL: GET_STATS\n"
    );

    device_ioctl(
        &telemetry_device,
        DEVICE_IOCTL_GET_STATS
    );


    /* ------------------------------------------
     * IOCTL: RESET
     * ------------------------------------------ */

    printf(
        "\n[USER] Sending IOCTL: RESET\n"
    );

    device_ioctl(
        &telemetry_device,
        DEVICE_IOCTL_RESET
    );


    /* Close device */

    device_close(
        &telemetry_device
    );


    printf(
        "\n========================================\n"
    );

    printf(
        "       TEST COMPLETED SUCCESSFULLY\n"
    );

    printf(
        "========================================\n"
    );


    return 0;
}
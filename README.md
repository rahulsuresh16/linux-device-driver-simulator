# Linux Device Driver Simulator

A Linux-based device driver simulator developed in C to demonstrate
character-device concepts, multithreading, synchronization, ring buffers,
IOCTL-style control operations, and fault handling.

## Overview

This project simulates the behavior of a Linux device driver in user space.

The simulated device provides:

- Device initialization
- Device open/close operations
- Read/write operations
- Ring-buffer based data storage
- Mutex-based synchronization
- IOCTL-style commands
- Device statistics
- Buffer-full detection
- Dropped-data tracking
- Device reset functionality
- Multithreaded sensor and reader simulation

## Architecture

```text
                SENSOR THREAD
                     |
                     | device_write()
                     v
          +----------------------+
          |   DEVICE SIMULATOR   |
          |                      |
          |    Mutex Lock        |
          |         |            |
          |         v            |
          |    Ring Buffer       |
          |      16 entries      |
          +----------+-----------+
                     |
                     | device_read()
                     v
                READER THREAD


              USER APPLICATION
                     |
                     | IOCTL
                     v
          +----------------------+
          |  Device Control      |
          |                      |
          | GET_STATUS           |
          | GET_STATS            |
          | RESET                |
          +----------------------+
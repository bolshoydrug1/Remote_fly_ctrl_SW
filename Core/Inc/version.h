#ifndef REMOTE_VERSION_H
#define REMOTE_VERSION_H

#include <stdint.h>

/* Версии наземного приёмопередатчика. Каждая часть занимает один байт. */
#define REMOTE_HW_VERSION_MAJOR  1
#define REMOTE_HW_VERSION_MINOR  0
#define REMOTE_FW_VERSION_MAJOR  0
#define REMOTE_FW_VERSION_MINOR  1

#if REMOTE_HW_VERSION_MAJOR < 0 || REMOTE_HW_VERSION_MAJOR > 255 || \
    REMOTE_HW_VERSION_MINOR < 0 || REMOTE_HW_VERSION_MINOR > 255 || \
    REMOTE_FW_VERSION_MAJOR < 0 || REMOTE_FW_VERSION_MAJOR > 255 || \
    REMOTE_FW_VERSION_MINOR < 0 || REMOTE_FW_VERSION_MINOR > 255
#error "Version components must be in the range 0..255"
#endif

/* DEVICE_INFO: старший байт — major, младший — minor. */
#define REMOTE_HW_VERSION ((uint16_t)((REMOTE_HW_VERSION_MAJOR << 8) | REMOTE_HW_VERSION_MINOR))
#define REMOTE_FW_VERSION ((uint16_t)((REMOTE_FW_VERSION_MAJOR << 8) | REMOTE_FW_VERSION_MINOR))

#endif /* REMOTE_VERSION_H */

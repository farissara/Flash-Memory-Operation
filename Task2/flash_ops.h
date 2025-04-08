#ifndef FLASH_OPS_H
#define FLASH_OPS_H

#include <stdint.h>
#include <stddef.h>

// Struct to store metadata and actual data in flash memory
typedef struct __attribute__((packed)) {
    uint32_t write_count; // Number of times this flash sector was written
    uint8_t data[256];    // User data stored in flash (fixed-size buffer)
    size_t data_len;      // Length of the valid data in the buffer
} flash_data_t;

// Flash memory operation prototypes
void flash_write_safe(uint32_t offset, const uint8_t *data, size_t data_len);
void flash_read_safe(uint32_t offset, uint8_t *buffer, size_t buffer_len);
void flash_erase_safe(uint32_t offset);

#endif // FLASH_OPS_H

#ifndef FLASH_OPS_H
#define FLASH_OPS_H

#include <stdint.h>
#include <stddef.h>

typedef struct __attribute__((packed)){
    uint32_t write_count; // Counter for the number of writes to this sector
    uint8_t data[256];    // Fixed-size array for data storage (adjust as needed)
    size_t data_len;      // Length of the data in bytes
} flash_data_t;

void flash_write_safe(uint32_t offset, const uint8_t *data, size_t data_len);
void flash_read_safe(uint32_t offset, uint8_t *buffer, size_t buffer_len);
void flash_erase_safe(uint32_t offset);

#endif // FLASH_OPS_H

#ifndef FLASH_OPS_H
#define FLASH_OPS_H

#include <stdint.h>
#include <stddef.h>

// Writes a block of data to flash memory safely
void flash_write_safe(uint32_t offset, const uint8_t *data, size_t data_len);

// Reads a block of data from flash memory safely
void flash_read_safe(uint32_t offset, uint8_t *buffer, size_t buffer_len);

// Erases a sector of flash memory safely
void flash_erase_safe(uint32_t offset);

#endif // FLASH_OPS_H

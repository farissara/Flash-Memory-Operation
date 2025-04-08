#include "flash_ops.h"
#include <stdio.h>
#include <string.h>
#include "pico/stdlib.h"
#include "hardware/flash.h"
#include "hardware/sync.h"

#define FLASH_TARGET_OFFSET (256 * 1024) // User data starts at 256KB
#define FLASH_SIZE PICO_FLASH_SIZE_BYTES // Total flash size on the Pico

// Safely writes data to flash memory
void flash_write_safe(uint32_t offset, const uint8_t *data, size_t data_len) {
    uint32_t flash_offset = FLASH_TARGET_OFFSET + offset;

    // Bounds check to prevent overflow into critical firmware areas
    if (flash_offset + data_len > FLASH_SIZE) {
        printf("Error: Write operation exceeds flash memory limit.\n");
        return;
    }

    // Disable interrupts to avoid interference during flash operations
    uint32_t ints = save_and_disable_interrupts();

    // Erase memory before writing (required by flash architecture)
    flash_range_erase(flash_offset, data_len);

    // Write the new data to flash
    flash_range_program(flash_offset, data, data_len);

    restore_interrupts(ints); // Restore normal interrupt behavior
    printf("Flash write successful! Sector %u.\n", offset);
}

// Safely reads data from flash memory
void flash_read_safe(uint32_t offset, uint8_t *buffer, size_t buffer_len) {
    uint32_t flash_offset = FLASH_TARGET_OFFSET + offset;

    // Prevent read overflow
    if (flash_offset + buffer_len > FLASH_SIZE) {
        printf("Error: Read operation exceeds flash memory limit.\n");
        return;
    }

    // Copy data directly from flash address space (XIP)
    memcpy(buffer, (void *)(XIP_BASE + flash_offset), buffer_len);
}

// Safely erases a flash memory sector
void flash_erase_safe(uint32_t offset) {
    uint32_t flash_offset = FLASH_TARGET_OFFSET + offset;

    // Prevent erase overflow
    if (flash_offset >= FLASH_SIZE) {
        printf("Error: Erase operation is out of bounds.\n");
        return;
    }

    // Disable interrupts during flash erase
    uint32_t ints = save_and_disable_interrupts();

    // Erase the flash sector (sector size defined by SDK)
    flash_range_erase(flash_offset, FLASH_SECTOR_SIZE);

    restore_interrupts(ints); // Re-enable interrupts
    printf("Flash erase successful at offset %u.\n", offset);
}

#include "flash_ops.h"
#include <stdio.h>
#include <string.h>
#include "pico/stdlib.h"
#include "hardware/flash.h"
#include "hardware/sync.h"

#define FLASH_TARGET_OFFSET (256 * 1024) // Reserved offset for user flash data
#define FLASH_SIZE PICO_FLASH_SIZE_BYTES // Maximum available flash space

// Writes structured data to flash at a specific offset.
// Stores metadata (write count, data length) alongside the data.
void flash_write_safe(uint32_t offset, const uint8_t *data, size_t data_len) {
    uint32_t flash_offset = FLASH_TARGET_OFFSET + offset;

    // Check bounds
    if (flash_offset + sizeof(flash_data_t) > FLASH_SIZE) {
        printf("Error: Write operation exceeds flash memory limit.\n");
        return;
    }

    static uint32_t last_offset = -1; // Initialized to an invalid offset
    flash_data_t flash_entry;

    // Read existing data from flash
    memcpy(&flash_entry, (void *)(XIP_BASE + flash_offset), sizeof(flash_data_t));

    // If writing to a new offset, reset write count
    if (last_offset != offset) {
        flash_entry.write_count = 1;
        last_offset = offset; // Update last_offset
    } else {
        flash_entry.write_count++; // Same offset, increment count
    }

    // Validate data size
    if (data_len > sizeof(flash_entry.data)) {
        printf("Error: Data too large to store in flash.\n");
        return;
    }

    // Copy new data and metadata
    memcpy(flash_entry.data, data, data_len);
    flash_entry.data_len = data_len;

    // Disable interrupts and write to flash
    uint32_t ints = save_and_disable_interrupts();
    flash_range_erase(flash_offset, sizeof(flash_data_t));
    flash_range_program(flash_offset, (uint8_t *)&flash_entry, sizeof(flash_data_t));
    restore_interrupts(ints);

    printf("Flash write successful! Sector %u written %u times.\n", offset, flash_entry.write_count);
}


// Reads structured data from flash and displays its metadata.
void flash_read_safe(uint32_t offset, uint8_t *buffer, size_t buffer_len) {
    uint32_t flash_offset = FLASH_TARGET_OFFSET + offset;

    // Validate read bounds
    if (flash_offset + sizeof(flash_data_t) > FLASH_SIZE) {
        printf("Error: Read operation exceeds flash memory limit.\n");
        return;
    }

    flash_data_t flash_entry;
    memcpy(&flash_entry, (void *)(XIP_BASE + flash_offset), sizeof(flash_data_t));

    // Only copy what the user asked for, within available data
    size_t copy_size = buffer_len < flash_entry.data_len ? buffer_len : flash_entry.data_len;
    memcpy(buffer, flash_entry.data, copy_size);
    buffer[copy_size] = '\0'; // Null-terminate for string output

    // Print metadata and contents
    printf("Flash Read:\n");
    printf("  - Write Count: %u\n", flash_entry.write_count);
    printf("  - Data Length: %zu\n", flash_entry.data_len);
    printf("  - Stored Data: %s\n", buffer);
}

// Erases the flash sector at a specified offset.
void flash_erase_safe(uint32_t offset) {
    uint32_t flash_offset = FLASH_TARGET_OFFSET + offset;

    // Check for memory overflow
    if (flash_offset + sizeof(flash_data_t) > FLASH_SIZE) {
        printf("Error: Erase operation is out of bounds.\n");
        return;
    }

    // Disable interrupts to safely perform erase
    uint32_t ints = save_and_disable_interrupts();
    flash_range_erase(flash_offset, sizeof(flash_data_t));
    restore_interrupts(ints);

    printf("Flash erase successful at offset %u.\n", offset);
}

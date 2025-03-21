#include "flash_ops.h"
#include <stdio.h>
#include <string.h>
#include "pico/stdlib.h"
#include "hardware/flash.h"
#include "hardware/sync.h"

#define FLASH_TARGET_OFFSET (256 * 1024) // Offset where user data starts (256KB into flash)
#define FLASH_SIZE PICO_FLASH_SIZE_BYTES // Total flash size available

// Function: flash_write_safe
// Writes data to flash memory at a specified offset, ensuring safety checks.
//
// Parameters:
// - offset: The offset from FLASH_TARGET_OFFSET where data is to be written.
// - data: Pointer to the data to be written.
// - data_len: Length of the data to be written.
void flash_write_safe(uint32_t offset, const uint8_t *data, size_t data_len) {
    uint32_t flash_offset = FLASH_TARGET_OFFSET + offset;

    // Bounds Checking
    if (flash_offset + sizeof(flash_data_t) > FLASH_SIZE) {
        printf("Error: Write operation exceeds flash memory limit.\n");
        return;
    }

    flash_data_t flash_entry;

    // Read the existing data to preserve write_count
    memcpy(&flash_entry, (void *)(XIP_BASE + flash_offset), sizeof(flash_data_t));

    // Increment write count
    flash_entry.write_count++;

    // Ensure data does not exceed allocated space
    if (data_len > sizeof(flash_entry.data)) {
        printf("Error: Data too large to store in flash.\n");
        return;
    }

    // Copy new data
    memcpy(flash_entry.data, data, data_len);
    flash_entry.data_len = data_len;

    // Disable interrupts
    uint32_t ints = save_and_disable_interrupts();

    // Erase flash sector before writing new data
    flash_range_erase(flash_offset, sizeof(flash_data_t));

    // Write updated structure back to flash
    flash_range_program(flash_offset, (uint8_t *)&flash_entry, sizeof(flash_data_t));

    // Restore interrupts
    restore_interrupts(ints);

    printf("Flash write successful! Sector %u written %u times.\n", offset, flash_entry.write_count);
}

// Function: flash_read_safe
// Reads data from flash memory into a buffer.
//
// Parameters:
// - offset: The offset from FLASH_TARGET_OFFSET where data is to be read.
// - buffer: Pointer to the buffer where read data will be stored.
// - buffer_len: Number of bytes to read.
void flash_read_safe(uint32_t offset, uint8_t *buffer, size_t buffer_len) {
    uint32_t flash_offset = FLASH_TARGET_OFFSET + offset;

    // Bounds Checking
    if (flash_offset + sizeof(flash_data_t) > FLASH_SIZE) {
        printf("Error: Read operation exceeds flash memory limit.\n");
        return;
    }

    flash_data_t flash_entry;

    // Read stored data
    memcpy(&flash_entry, (void *)(XIP_BASE + flash_offset), sizeof(flash_data_t));

    // Copy only the requested amount of data
    size_t copy_size = buffer_len < flash_entry.data_len ? buffer_len : flash_entry.data_len;
    memcpy(buffer, flash_entry.data, copy_size);
    buffer[copy_size] = '\0'; // Ensure null termination for strings

    // Display stored metadata
    printf("Flash Read:\n");
    printf("  - Write Count: %u\n", flash_entry.write_count);
    printf("  - Data Length: %zu\n", flash_entry.data_len);
    printf("  - Stored Data: %s\n", buffer);
}


// Function: flash_erase_safe
// Erases a sector of the flash memory.
//
// Parameters:
// - offset: The offset from FLASH_TARGET_OFFSET where the erase starts.
void flash_erase_safe(uint32_t offset) {
    uint32_t flash_offset = FLASH_TARGET_OFFSET + offset;

    // Bounds Checking
    if (flash_offset + sizeof(flash_data_t) > FLASH_SIZE) {
        printf("Error: Erase operation is out of bounds.\n");
        return;
    }

    // Disable interrupts before erase
    uint32_t ints = save_and_disable_interrupts();

    // Erase full structure space
    flash_range_erase(flash_offset, sizeof(flash_data_t));

    // Restore interrupts
    restore_interrupts(ints);

    printf("Flash erase successful at offset %u.\n", offset);
}


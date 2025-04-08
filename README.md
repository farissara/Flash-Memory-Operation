# CAP Worksheet 1 Part 1 

## Table of Contents
- [Introduction](#introduction)
- [Understanding Flash Memory on Pico](#understanding-flash-memory-on-pico)
- [Features of This Project](#features-of-this-project)
  - [Implemented Features](#implemented-features)
- [File Structure](#file-structure)
- [Dependencies](#dependencies)
- [Building the Project](#building-the-project)
- [Running the Project](#running-the-project)
- [CLI Commands](#cli-commands)
  - [Writing Data to Flash](#writing-data-to-flash)
  - [Reading Data from Flash](#reading-data-from-flash)
  - [Erasing a Flash Sector](#erasing-a-flash-sector)
- [Code Explanation](#code-explanation)
- [Safety Considerations](#safety-considerations)
- [Task 2](#task-2)
  - [Overview](#overview)
  - [Features](#features)
  - [CLI Commands](#cli-commands-1)
    - [Writing Data to Flash](#writing-data-to-flash-1)
    - [Reading Data from Flash](#reading-data-from-flash-1)
    - [Erasing a Flash Sector](#erasing-a-flash-sector-1)
  - [Code Explanation](#code-explanation-1)
  - [Safety Considerations](#safety-considerations-1)
  
## Introduction
This project explores flash memory operations on the Raspberry Pi Pico, a microcontroller board.  The goal is to develop safe and efficient methods for writing, reading and erasing data in the Pico's internal flash memory while ensuring data integrity and preventing unintended memory corruption.

This project includes two main tasks:
  1. **Task 1:** Implement basic flash memory operations (write, read, erase) with safety mechanisms.
  2. **Task 2:** Enhance the system to store structured data with metadata, such as a write counter, for better tracking and management.

## Understanding Flash Memory on Pico 
  - The Pico's 2MB flash memory is non-volatile, meaning data is retained even after power is lost
  - Flash memory is organised into sector and pages
  - Writing to flash requires erasing the entire sector first, as flash memory cannot overwrite existing data directly
  - Excessive writes to flash memory can cause wear, as each sector has limited number of write cycles



## Features of This Project 
This project provides safe implementations for managing flash memory.

### Implemented Features
  - Safe Flash Write, securely writes data to the Pico's flash memory (`flash_write_safe`)
  - Safe Flash Read, retrieve stored data from the flash memory (`flash_read_safe`)
  - Safe Flash Erase, safely erase a sector of flash memory  (`flash_erase_safe`)
  
  Each functions follows strict memory safety guidelines to prevent corrupting firmware or reading invalid memory locations


## File Structure 
```
  Project Root
│-- CMakeLists.txt            # Configuration for building the project
│-- pico_sdk_import.cmake     # Raspberry Pi Pico SDK import
│-- main.c                    # Entry point of the application
│-- cli.c                     # CLI command execution
│-- cli.h                     # CLI function declarations
│-- custom_fgets.c            # implementation for safe input handling
│-- custom_fgets.h            # Header file for custom fgets
│-- flash_ops.c               # Flash memory operations
│-- flash_ops.h               # Header for flash operations
```

## Dependencies 
To build and run this project, you will need:
 - Raspberry Pi Pico SDK
 - CMake (≥ 3.13)
 - GCC ARM toolchain

## Building the Project 
1. Ensure SDK is installed: Install and configure the Raspberry Pi Pico SDK.
2. Fork the project on gitlab:
 https://gitlab.uwe.ac.uk/f4-barnes/cap_template
3. Clone the repository:
  ```c
   git clone https://gitlab.uwe.ac.uk/f2-sara/cap_template.git
   cd cap_template
  ```
4. Create a build directory:
 ```c
 mkdir build && cd build
 ```
5. Generate build files with CMake:
 ```c
 cmake..
 ```
6. Compile the project:
 ```c
 make
 ```

## Running the Project 
1. Connect the Raspberry Pi Pico while holding the bootsel button to your computer via USB
2. Open the build folder of the project
3. Drag the uf2 file from the build folder to the Pico Directory as it automatically opens on your screen
4. Open Tera Term and select 'Serial' then Select the Pico 
5. enter the commands in the terminal of Tera Term

## CLI Commands
### Writing Data to Flash
```c
FLASH_WRITE <sector_number> "data"
```

#### Example:
```c
FLASH_WRITE 0 "Hello World"
```
![Flash Write](TASK1.1.png)

### Reading Data from Flash
```c
FLASH_READ <sector_number> <length>
```
#### Example:
```c
FLASH_READ 0 11
```
![Flash Read](TASK1.2.png)
### Erasing a Flash Sector
```c
FLASH_ERASE <sector_number>
```
####  Example:
```c
FLASH_ERASE 0
```
![Flash Erase](TASK1.3.png)

## Code Explanation 

### `main.c`
Purpose: Serves as the entry point, initializing I/O and running an infinite CLI loop to accept user commands.

 - **Key Components:**
     - `stdio_init_all()`: Initializes standard I/O for USB communication.
     - `stdio_usb_connected()`: Waits for a USB connection to ensure the terminal is ready.
     - CLI Loop: Continuously prompts for input, reads commands via `custom_fgets`, and delegates execution to `execute_command`.

```c
// Entry point of the program
int main() {
    stdio_init_all(); // Initialize all standard I/O interfaces
    char command[256]; // Buffer to store user input commands

    // Wait until the USB serial connection is established
    while (!stdio_usb_connected()) {
        sleep_ms(100); // Delay to avoid busy-waiting
    }

    // Main command loop: accepts and executes commands repeatedly
    while (1) {
        printf("\nEnter command: ");
        custom_fgets(command, sizeof(command), stdin); // Secure input handler
        execute_command(command); // Pass the input to command executor
    }

    return 0;
}
```

### `cli.c` and `cli.h`
**Purpose:** Parses CLI commands and calls appropriate functions in `flash_ops.c`.

 - **Key Function**: `execute_command`
     - **Logic:**
         - Tokenizes the input string using `strtok` to separate the command and arguments.
         - Matches the command to `FLASH_WRITE`, `FLASH_READ`, or `FLASH_ERASE`.
         - Extracts arguments (e.g., sector number, data) and calls the appropriate `flash_ops` function.

```c
// Parses user input and dispatches flash operations accordingly
void execute_command(char *command) {
    char *token = strtok(command, " "); // Tokenize the command input

    if (token == NULL) {
        printf("\nInvalid command\n");
        return;
    }

    // Command: FLASH_WRITE <address> "data"
    if (strcmp(token, "FLASH_WRITE") == 0) {
        token = strtok(NULL, " "); // Get address
        if (token == NULL) {
            printf("\nFLASH_WRITE requires an address and data\n");
            return;
        }
        uint32_t address = atoi(token); // Convert address to integer

        token = strtok(NULL, "\""); // Get data within quotes
        if (token == NULL) {
            printf("\nInvalid data format for FLASH_WRITE\n");
            return;
        }

        flash_write_safe(address, (uint8_t *)token, strlen(token)); // Execute write
    }
```

`flash_ops.c` and `flash_ops.h`
**Purpose:** Implements the core flash memory operations with safety features.

 ### `flash_write_safe`:
```c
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
```
  - **Explanation:** Calculates the target address, checks bounds to prevent overwriting critical memory, disables interrupts to ensure atomicity, erases the sector, writes the data and restores interrupts.  Uses Pico SDK functions `flash_range_erase` and `flash_range_program`.

 ###  `flash_read_safe`:
```c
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
```
  - **Explanation:** Computes the read address, validates bounds and copies data from flash (mapped at `XIP_BASE`) to the buffer using `memcpy`.  No interrupts are disabled as reading is non-destructive.


 ### `flash_erase_safe`:
```c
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
```
  - **Explanation:** Ensures the erase operation stays within bounds, disables interrupts, erases a full sector (4KB) and restores interrupts.  Uses a fixed sector size for consistency.

### `custom_fgets.c` and `custom_fgets.h`
Purpose: Custom fgets implementation for secure input handling
```c
char* custom_fgets(char* str, int n, FILE* stream) {
    int i = 0;
    while (i < n - 1) {
        int ch = getchar();
        if (ch == '\n' || ch == '\r') {
            str[i] = '\0';
            return str;
        } else if (ch == '\b' || ch == 0x7F) {
            if (i > 0) {
                i--;
                printf("\b \b");
            }
        } else if (ch >= 32 && ch <= 126) {
            str[i++] = (char)ch;
            printf("%c", ch);
        }
    }
    str[i] = '\0';
    return str;
}
```

## Safety Considerations
 - **Bounds Checking:** All flash operations verify that the target address and size stay within the 2MB flash limit (`FLASH_SIZE`).
 - **Interrupt Handling:** Critical operations (write/erase) disable interrupts to prevent corruption from concurrent access. 
 - **Error Handling:** Functions print descriptive errors and return early if operations are invalid, enhancing reliability.

 -----------------

# Task 2

## Overview
This project enhances the basic flash storage CLI for the Raspberry Pi Pico by introducing structured data storage in flash memory. Instead of storing raw data, a structured block containing metadata is used to keep track of the number of writes and manage data integrity

## Features 
 - Structured Flash Memory Storage: Data is stored in a `flash_data_t` structure, including a write count and data length metadata.

 - Write Count Tracking: Every write operation increments a counter to track the number of times data is modified.

 - Safe Flash Read/Write Operations: Ensures data is safely read and written with proper bounds checking 

 - Flash Memory Sector Erasure: Allows erasing a flash memory sector while maintaining data integrity.

 ## CLI Commands
### Writing Data to Flash
```c++
FLASH_WRITE <sector_number> "data"
```
#### Example:
```c++
FLASH_WRITE 0 "Hello World"
```
![Flash Write](TASK2.1.png)

### Reading Data from Flash
```c++
FLASH_READ <sector_number> <length>
```
#### Example:
```c++
FLASH_READ 0 11
```
![Flash Read](TASK2.2.png)

### Erasing a Flash Sector
```c++
FLASH_ERASE <sector_number>
```
####  Example:
```c++
FLASH_ERASE 0
```
![Flash Erase](TASK2.3.png)

## Code Explanation
### `flash_ops.h` - Structured Flash Data Definition
```c++
typedef struct __attribute__((packed)) {
    uint32_t write_count; // Number of times this flash sector was written
    uint8_t data[256];    // User data stored in flash (fixed-size buffer)
    size_t data_len;      // Length of the valid data in the buffer
} flash_data_t;
```
 - **Explanation:** Defines a structure to store metadata (write count) alongside data, with a 256-byte buffer to limit memory usage and simplify management

### `flash_write_safe` - Writing Structured Data to Flash
```c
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
```
 - **Explanation:** Reads the existing structure (if any), increments the write count, checks if the input data fits in the buffer, copies the data, updates the length and writes the entire structure back to flash.  The size of the erase/write is fixed to `sizeof(flash_data_t)` for consistency.

### `flash_read_safe` - Reading Structured Data to Flash
```c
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
```
 - **Explanation:** Reads the full structure from flash, determines how much data to copy based on the requested length and stored length, ensures null-termination for string safety and prints metadata along with the data.

### `flash_erase_safe` - Erasing a Flash Sector
```c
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

```
 - **Explanation:** Updated to erase the size of the `flash_data_t` structure rather than a full sector, aligning with Task 2's approach.  Maintains safety bounds checking and interrupt handling 

 ### `custom_fgets.c` and `custom_fgets.h`

 ```c
// Custom implementation of fgets that handles backspace and echoing
char* custom_fgets(char* str, int n, FILE* stream) {
    int i = 0;

    // Loop to read character-by-character input
    while (i < n - 1) {
        int ch = getchar(); // Read a single character

        // Handle Enter (newline or carriage return)
        if (ch == '\n' || ch == '\r') {
            str[i] = '\0'; // Null-terminate input
            return str;
        }

        // Handle backspace or delete key
        else if (ch == '\b' || ch == 0x7F) {
            if (i > 0) {
                i--; // Move back one character
                printf("\b \b"); // Remove last character visually
            }
        }

        // Printable ASCII range
        else if (ch >= 32 && ch <= 126) {
            str[i++] = (char)ch;
            printf("%c", ch); // Echo character
        }

        // Non-printable characters are ignored
    }

    str[i] = '\0'; // Null-terminate in case of overflow
    return str;
}
```
  - **Explanation:** Reads characters one by one, supporting backspace for corrections, accepting printable ASCII characters and terminating on newline/carriage return.  Ensures the buffer doesmt overflow by respecting the size limit `n`.

  ## Safety Considerations
 - **Bounds Checking:** All flash operations verify that the target address and size stay within the 2MB flash limit (`FLASH_SIZE`).
 - **Interrupt Handling:** Critical operations (write/erase) disable interrupts to prevent corruption from concurrent access. 
 - **Error Handling:** Functions print descriptive errors and return early if operations are invalid, enhancing reliability.
 - **Wear Management:** Task 2’s write count tracking helps monitor usage, aiding in wear leveling strategies.
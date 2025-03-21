# CAP Worksheet 1 Part 1 

## Introduction
This project explores flash memory operations on the Raspberry Pi Pico, a microcontroller board.  The goal is to develop safe and efficient methods for writing, reading and erasing data in the Pico's internal flash memory while ensuring data integrity and prevening unintended memory corruption.

## Understanding Flash Memory on Pico 
  - The Pico's 2MB flash memore is non-volatile, meaning data is retained even after power is lost
  - Flash memory is organised into sector and pages
  - Writing to flash requires erasing the entire sector first, as flash memory cannot overwrite existing data directly
  - Excessive writes to flash memory can cause wear, as each sector has limited number of write cycles



## Features of This Project 
This project provides safe implementations for managing flash memory.

### Implemented Features
  - Safe Flash Write, securely writes data to the Pico's flash memory (`flash_write_safe`)
  - Safe Flash Read, retrieve stored data from the flash memory (`flash_read_safe`)
  - Safe Flash Erase, safely erase a sector of flash memory  (`flash_erase_safe`)
  
  Each functions follows strict memory safety guidlines to prevent corrupting firmware or reading invalid memory locations


## File Structure 
```
📂 Project Root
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
  ```c++
   git clone https://gitlab.uwe.ac.uk/f2-sara/cap_template.git
   cd cap_template
  ```
4. Create a build directory:
 ```c++
 mkdir build && cd build
 ```
5. Generate build files with CMake:
 ```c++
 cmake..
 ```
6. Compile the project:
 ```c++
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
```c++
FLASH_WRITE <sector_number> "data"
```
#### Example:
```c++
FLASH_WRITE 0 "Hello World"
```

### Reading Data from Flash
```c++
FLASH_READ <sector_number> <length>
```
#### Example:
```c++
FLASH_READ 0 11
```

### Erasing a Flash Sector
```c++
FLASH_ERASE <sector_number>
```
####  Example:
```c++
FLASH_ERASE 0
```

## Code Explanation 

`main.c`
Purpose: Initialises I/O, waits for USB connection, and executes commands.

```c++
int main() {
    stdio_init_all();
    char command[256];

    while (!stdio_usb_connected()) {
        sleep_ms(100);
    }

    while (1) {
        printf("\nEnter command: ");
        custom_fgets(command, sizeof(command), stdin);
        execute_command(command);
    }
    return 0;
}
```

`cli.c` and `cli.h`
Purpose: Parses CLI commands and calls appropriate functions in `flash_ops.c`.

```c++
void execute_command(char *command) {
    char *token = strtok(command, " ");
    if (token == NULL) {
        printf("\nInvalid command\n");
        return;
    }

    if (strcmp(token, "FLASH_WRITE") == 0) {
        token = strtok(NULL, " ");
        if (token == NULL) return;
        uint32_t address = atoi(token);
        token = strtok(NULL, "\"");
        if (token == NULL) return;
        flash_write_safe(address, (uint8_t *)token, strlen(token));
    }
}
```

`flash_ops.c` and `flash_ops.h`
Purpose: Implements safe flash memory operations

Writing Data
```c++
void flash_write_safe(uint32_t offset, const uint8_t *data, size_t data_len) {
    uint32_t flash_offset = FLASH_TARGET_OFFSET + offset;
    if (flash_offset + data_len > FLASH_SIZE) {
        printf("Error: Write exceeds flash limit.\n");
        return;
    }
    uint32_t ints = save_and_disable_interrupts();
    flash_range_erase(flash_offset, data_len);
    flash_range_program(flash_offset, data, data_len);
    restore_interrupts(ints);
}
```

Reading Data
```c++
void flash_read_safe(uint32_t offset, uint8_t *buffer, size_t buffer_len) {
    uint32_t flash_offset = FLASH_TARGET_OFFSET + offset;
    if (flash_offset + buffer_len > FLASH_SIZE) {
        printf("Error: Read exceeds flash limit.\n");
        return;
    }
    memcpy(buffer, (void *)(XIP_BASE + flash_offset), buffer_len);
}
```

Erasing a Flash Sector
```c++
void flash_erase_safe(uint32_t offset) {
    uint32_t flash_offset = FLASH_TARGET_OFFSET + offset;
    if (flash_offset >= FLASH_SIZE) {
        printf("Error: Erase out of bounds.\n");
        return;
    }
    uint32_t ints = save_and_disable_interrupts();
    flash_range_erase(flash_offset, FLASH_SECTOR_SIZE);
    restore_interrupts(ints);
}
```

`custom_fgets.c` and `custom_fgets.h`
Purpose: Custom fgets implementation for secure input handling
```c++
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
 - Bounds Checking: Prevents exceeding flash memory limits
 - Interrupt Handling: Disables interrupts during flash operations 
 - Error Handling: Ensures invalid operations are handled safely

 -----------------

# Task 2

## Overview
This project enhances the basic flash storage CLI for the Raspberry Pi Pico by introducing structured data storage in flash memory. Instead of storing raw data, a structured block containing metadata is used to keep track of the number of writes and manage data integrity

## Features 
 - Structured Flash Memory Storage: Data is stored along with metadata, including a write count.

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

### Reading Data from Flash
```c++
FLASH_READ <sector_number> <length>
```
#### Example:
```c++
FLASH_READ 0 11
```

### Erasing a Flash Sector
```c++
FLASH_ERASE <sector_number>
```
####  Example:
```c++
FLASH_ERASE 0
```

## Code Explanation
### `flash_ops.h` - Structured Flash Data Definition
```c++
typedef struct {
    uint32_t write_count; // Number of times this sector has been written
    uint8_t data[256];    // Data storage buffer
    size_t data_len;      // Length of stored data
} flash_data_t;
```

### `flash_ops.c` - Writing Structured Data to Flash
```c++
void flash_write_safe(uint32_t offset, const uint8_t *data, size_t data_len) {
    uint32_t flash_offset = FLASH_TARGET_OFFSET + offset;
    if (flash_offset + sizeof(flash_data_t) > FLASH_SIZE) {
        printf("Error: Write exceeds flash memory limit.\n");
        return;
    }
    flash_data_t flash_entry;
    memcpy(&flash_entry, (void *)(XIP_BASE + flash_offset), sizeof(flash_data_t));
    flash_entry.write_count++;
    if (data_len > sizeof(flash_entry.data)) {
        printf("Error: Data too large.\n");
        return;
    }
    memcpy(flash_entry.data, data, data_len);
    flash_entry.data_len = data_len;
    uint32_t ints = save_and_disable_interrupts();
    flash_range_erase(flash_offset, sizeof(flash_data_t));
    flash_range_program(flash_offset, (uint8_t *)&flash_entry, sizeof(flash_data_t));
    restore_interrupts(ints);
    printf("Flash write successful! Write count: %u\n", flash_entry.write_count);
}
```

### `flash_ops.c` - Reading Structured Data to Flash
```c++
void flash_read_safe(uint32_t offset, uint8_t *buffer, size_t buffer_len) {
    uint32_t flash_offset = FLASH_TARGET_OFFSET + offset;
    if (flash_offset + sizeof(flash_data_t) > FLASH_SIZE) {
        printf("Error: Read exceeds flash memory limit.\n");
        return;
    }
    flash_data_t flash_entry;
    memcpy(&flash_entry, (void *)(XIP_BASE + flash_offset), sizeof(flash_data_t));
    size_t copy_size = buffer_len < flash_entry.data_len ? buffer_len : flash_entry.data_len;
    memcpy(buffer, flash_entry.data, copy_size);
    buffer[copy_size] = '\0';
    printf("Flash Read:\n  - Write Count: %u\n  - Data Length: %zu\n  - Stored Data: %s\n",
            flash_entry.write_count, flash_entry.data_len, buffer);
}
```

### `flash_ops.c` - Erasing a Flash Sector
```c++
void flash_erase_safe(uint32_t offset) {
    uint32_t flash_offset = FLASH_TARGET_OFFSET + offset;
    if (flash_offset + sizeof(flash_data_t) > FLASH_SIZE) {
        printf("Error: Erase operation out of bounds.\n");
        return;
    }
    uint32_t ints = save_and_disable_interrupts();
    flash_range_erase(flash_offset, sizeof(flash_data_t));
    restore_interrupts(ints);
    printf("Flash erase successful at offset %u.\n", offset);
}
```
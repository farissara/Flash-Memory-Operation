#include "cli.h"
#include "flash_ops.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "custom_fgets.h"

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

    // Command: FLASH_READ <address> <length>
    else if (strcmp(token, "FLASH_READ") == 0) {
        token = strtok(NULL, " ");
        if (token == NULL) {
            printf("\nFLASH_READ requires an address and length\n");
            return;
        }
        uint32_t address = atoi(token);

        token = strtok(NULL, " ");
        if (token == NULL) {
            printf("\nInvalid length for FLASH_READ\n");
            return;
        }
        size_t length = atoi(token);

        uint8_t buffer[length + 1]; // Allocate buffer (+1 to null-terminate safely)
        flash_read_safe(address, buffer, length);
        buffer[length] = '\0';

        printf("\nData: %s\n", buffer); // Print retrieved data
    }

    // Command: FLASH_ERASE <address>
    else if (strcmp(token, "FLASH_ERASE") == 0) {
        token = strtok(NULL, " ");
        if (token == NULL) {
            printf("FLASH_ERASE requires an address\n");
            return;
        }
        uint32_t address = atoi(token);
        flash_erase_safe(address); // Execute erase
    }

    // Unknown command handler
    else {
        printf("\nUnknown command\n");
    }
}

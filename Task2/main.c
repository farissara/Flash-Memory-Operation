#include <stdio.h>
#include "pico/stdlib.h"
#include "cli.h"
#include "custom_fgets.h"

// Entry point for the application
int main() {
    stdio_init_all(); // Initialize I/O for the Pico
    char command[256]; // Buffer for user command input

    // Wait until the USB serial connection is ready
    while (!stdio_usb_connected()) {
        sleep_ms(100);
    }

    // Continuously read and execute user commands
    while (1) {
        printf("\nEnter command: ");
        custom_fgets(command, sizeof(command), stdin); // Read user input
        execute_command(command); // Execute flash memory operation
    }

    return 0;
}

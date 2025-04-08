#include <stdio.h>
#include "pico/stdlib.h"
#include "cli.h"
#include "custom_fgets.h"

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

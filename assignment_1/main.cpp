#include "mbed.h"

#define WAIT_TIME_MS 500ms

// Connect an LED (not blue) to an output with an appropriate resistor
DigitalOut led(D2); // Assuming D2 is the pin connected to the LED

int main() {
    // Configure the IO as output
    led = 0; // Initial state: LED off

    // Configure the serial port with baud rate 115200
    Serial pc(USBTX, USBRX, 115200);

    while (1) {
        // Read 1 byte from the serial port
        char input;
        if (pc.readable()) {
            input = pc.getc();

            // If the byte is '0', turn the LED off
            if (input == '0') {
                led = 0;
            }
            // If the byte is '1', turn the LED on
            else if (input == '1') {
                led = 1;
            }
            // Ignore other characters
        }

        // Optional: Print the current state of the LED
        pc.printf("led = %d\r\n", (uint8_t)led.read());

        // Optional: Add a delay to avoid busy-waiting and reduce CPU usage
        ThisThread::sleep_for(WAIT_TIME_MS);
    }
}

# Arduino FreeRTOS: UART Buffer & Software Timer

This project demonstrates how to run a highly optimized FreeRTOS environment on an Arduino UNO (ATmega328P), keeping RAM usage to an absolute minimum while maintaining robust multitasking capabilities.

## Features
1. **Buffered UART Processing**: Reads incoming serial characters, stores them safely in a statically allocated 7-character buffer, and prints the full string only when a delimiter (Newline/Enter) is received.
2. **Software Timers**: Replaces the traditional "Blink Task" with a FreeRTOS Software Timer (`Timer Service Task`). This drastically reduces RAM consumption by eliminating the need for a dedicated task stack just to blink an LED.
3. **Flash Memory Optimization**: All static strings use the `F()` macro to keep them in PROGMEM, saving precious SRAM.

## Hardware Requirements
* Arduino UNO (or any ATmega328P based board)
* Serial connection (115200 baud)
* Built-in LED on Pin 13

## Software Requirements
* PlatformIO or Arduino IDE
* Library: `Arduino_FreeRTOS` (by Richard Barry / feilipu)

## How to Test
1. Flash the code to your Arduino.
2. Open the Serial Monitor and set the baud rate to **115200**. Ensure the line ending is set to **"Newline"**, **"Carriage Return"**, or **"Both NL & CR"**.
3. Verify that the system startup message appears and the built-in LED starts blinking at 1 Hz.
4. Type a word up to 7 letters (e.g., `HELLO`) and press **Enter**.
5. The console will print: `Valid word: [HELLO]`.
6. If you type more than 7 letters before pressing Enter, the system will reject it with an error to prevent memory overflow.
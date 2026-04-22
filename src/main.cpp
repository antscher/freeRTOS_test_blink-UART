#include <Arduino.h>
#include <Arduino_FreeRTOS.h>
#include <timers.h> // Essential for using Software Timers

#define LED_PIN 13

// Prototypes
void TaskUARTProcess(void *pvParameters);
void vBlinkTimerCallback(TimerHandle_t xTimer); // Timer Callback Prototype

void setup() {
    Serial.begin(115200);
    while (!Serial) { ; } 
    
    Serial.println(F("=== System Startup with Timer ==="));
    pinMode(LED_PIN, OUTPUT);

    // 1. UART processing task (We keep our classic task)
    BaseType_t tUart = xTaskCreate(TaskUARTProcess, "Process", 130, NULL, 2, NULL);
    
    // 2. Creation of the Software Timer instead of a Task
    TimerHandle_t xBlinkTimer = xTimerCreate(
        "TimerLED",                  // Name for debugging
        pdMS_TO_TICKS(500),          // Period (500 ms)
        pdTRUE,                      // Auto-reload (pdTRUE = loop, pdFALSE = one-shot)
        (void *) 0,                  // Timer ID (useful if one callback handles multiple timers)
        vBlinkTimerCallback          // The function to call
    );

    // Verification and Launch
    if (tUart == pdPASS && xBlinkTimer != NULL) {
        
        // The Timer must be started manually before the Scheduler
        xTimerStart(xBlinkTimer, 0);
        
        Serial.println(F("Launching the Scheduler..."));
        vTaskStartScheduler();
    } else {
        Serial.println(F("Critical allocation error!"));
        while(1); 
    }
}

void loop() {
    // Left empty (FreeRTOS Idle Task)
}

/* =========================================================================
   THE CLASSIC TASK
   ========================================================================= */

/* =========================================================================
   THE CLASSIC TASK
   ========================================================================= */

void TaskUARTProcess(void *pvParameters) {
    (void) pvParameters;
    char buffer[8]; // 7 characters max + '\0'
    uint8_t index = 0; 

    for (;;) {
        // Read directly from the hardware serial buffer
        while (Serial.available() > 0) {
            char receivedChar = Serial.read();

            // Case 1: End of word detected (Newline \n OR Carriage Return \r)
            if (receivedChar == '\r' || receivedChar == '\n') {
                
                // We only process the word if we actually collected letters.
                // This prevents empty prints if the monitor sends BOTH \r and \n.
                if (index > 0) {
                    buffer[index] = '\0'; // Null-terminate the string
                    Serial.print(F("Valid word: ["));
                    Serial.print(buffer);
                    Serial.println(F("]"));
                    
                    index = 0; // Reset for the next word
                }
            } 
            // Case 2: Accumulate letters if there is space (< 7)
            else if (index < 7) {
                buffer[index] = receivedChar;
                index++;
            } 
            // Case 3: Overflow (word is 8 letters or more)
            else {
                Serial.println(F("Error: Word too long! Resetting."));
                index = 0; // Clear the buffer to prevent memory corruption
            }
        }
        
        // CRUCIAL PAUSE: Allows the CPU to handle other OS tasks (like the Timer)
        vTaskDelay(pdMS_TO_TICKS(20));
    }
}

/* =========================================================================
   THE TIMER CALLBACK (Replaces TaskLED)
   ========================================================================= */

// This function is called automatically by the OS every 500ms
void vBlinkTimerCallback(TimerHandle_t xTimer) {
    // Forbidden to put a delay() or blocking code here! 
    // We just change the state and exit quickly.
    digitalWrite(LED_PIN, !digitalRead(LED_PIN)); 
}
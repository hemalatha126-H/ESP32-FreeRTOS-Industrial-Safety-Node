ESP32 FreeRTOS Industrial Safety Node

A real-time, multi-tasking embedded firmware system built on the ESP32 using FreeRTOS (C/C++). Designed for industrial safety monitoring, the system decouples sensor data acquisition, UART telemetry logging, and high-priority hardware interrupt handling using thread-safe RTOS primitives.
Live Wokwi Simulation: https://wokwi.com/projects/483299198043845633

System Architecture & FreeRTOS Features

• Deterministic Task Scheduling: Splits firmware operations into three independent FreeRTOS tasks (vSensorTask, vLoggerTask, and vEmergencyTask) using non-blocking vTaskDelay() calls.
• Thread-Safe Inter-Task Communication: Uses a FreeRTOS Queue (xQueueCreate) to safely pass structured sensor telemetry (SensorData_t) between the acquisition task and the logger task without race conditions.
• Low-Latency Hardware Interrupts (ISR): Attaches a falling-edge external interrupt on GPIO 4 (IRAM_ATTR) that defers processing to a high-priority emergency task using a Binary Semaphore (xSemaphoreGiveFromISR).
• Automated & Manual Hazard Alerts: Triggers continuous visual warnings on GPIO 2 when gas levels exceed 400 ppm, and executes an immediate rapid-blink override sequence upon manual emergency button activation.

Hardware & Pin Mapping


Component	ESP32 Pin	Function
Emergency Push Button
	GPIO 4 (with internal INPUT_PULLUP)	Triggers falling-edge hardware ISR for immediate emergency alert
Alert Status LED
	GPIO 2 (Onboard / External LED)	Indicates high gas threshold (> 400 ppm) or manual emergency state
UART Telemetry
	TX0 / RX0 (115200 baud)	Streams real-time timestamped sensor logs and system alerts


Simulation Output


How to Run

1. Open the Live Wokwi Simulation link above (or flash esp32_freertos_node.ino onto an ESP32 DevKit V1 using Arduino IDE).
2. Open the Serial Monitor at 115200 baud to observe periodic [TELEMETRY] logs every 500 ms.
3. Press the push button wired to GPIO 4 to test the immediate [CRITICAL] interrupt-driven emergency response.

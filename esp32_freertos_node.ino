#include <Arduino.h>

#define BUTTON_PIN 4
#define ALERT_LED  2

QueueHandle_t sensorQueue;
SemaphoreHandle_t emergencySemaphore;

typedef struct {
  int gasLevel;
  uint32_t timestamp;
} SensorData_t;

void IRAM_ATTR onEmergencyButtonPress() {
  BaseType_t xHigherPriorityTaskWoken = pdFALSE;
  xSemaphoreGiveFromISR(emergencySemaphore, &xHigherPriorityTaskWoken);
  if (xHigherPriorityTaskWoken) {
    portYIELD_FROM_ISR();
  }
}

void vSensorTask(void *pvParameters) {
  SensorData_t data;
  for (;;) {
    data.gasLevel = random(150, 450);
    data.timestamp = millis();

    if (xQueueSend(sensorQueue, &data, pdMS_TO_TICKS(10)) != pdPASS) {
      Serial.println("[WARN] Queue full! Data dropped.");
    }
    vTaskDelay(pdMS_TO_TICKS(500));
  }
}

void vLoggerTask(void *pvParameters) {
  SensorData_t receivedData;
  for (;;) {
    if (xQueueReceive(sensorQueue, &receivedData, portMAX_DELAY) == pdPASS) {
      Serial.printf("[TELEMETRY] Time: %lu ms | Gas Level: %d ppm\n",
                    receivedData.timestamp, receivedData.gasLevel);

      if (receivedData.gasLevel > 400) {
        Serial.println("[ALERT] High gas threshold exceeded!");
        digitalWrite(ALERT_LED, HIGH);
      } else {
        digitalWrite(ALERT_LED, LOW);
      }
    }
  }
}

void vEmergencyTask(void *pvParameters) {
  for (;;) {
    if (xSemaphoreTake(emergencySemaphore, portMAX_DELAY) == pdTRUE) {
      Serial.println("\n[CRITICAL] Manual Emergency Triggered via ISR!");
      for (int i = 0; i < 6; i++) {
        digitalWrite(ALERT_LED, !digitalRead(ALERT_LED));
        vTaskDelay(pdMS_TO_TICKS(150));
      }
      digitalWrite(ALERT_LED, LOW);
    }
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(ALERT_LED, OUTPUT);
  pinMode(BUTTON_PIN, INPUT_PULLUP);

  sensorQueue = xQueueCreate(5, sizeof(SensorData_t));
  emergencySemaphore = xSemaphoreCreateBinary();

  attachInterrupt(digitalPinToInterrupt(BUTTON_PIN), onEmergencyButtonPress, FALLING);

  xTaskCreate(vSensorTask,    "SensorTask",    2048, NULL, 1, NULL);
  xTaskCreate(vLoggerTask,    "LoggerTask",    2048, NULL, 1, NULL);
  xTaskCreate(vEmergencyTask, "EmergencyTask", 2048, NULL, 3, NULL);
}

void loop() {
  vTaskDelete(NULL);
}


#include <Arduino_FreeRTOS.h>
#include <semphr.h>
#include <Servo.h>

// Semaphore
SemaphoreHandle_t xPakanSemaphore;

// Pin
const int servoPin = 9;
const int ledPin = 13;

Servo feederServo;

// Task
void TaskTimer(void *pvParameters);
void TaskFeeder(void *pvParameters);

void setup() {
  Serial.begin(9600);
  pinMode(ledPin, OUTPUT);

  xPakanSemaphore = xSemaphoreCreateBinary();

  if (xPakanSemaphore != NULL) {
    xTaskCreate(TaskTimer, "Timer", 128, NULL, 1, NULL);
    xTaskCreate(TaskFeeder, "Feeder", 128, NULL, 2, NULL);
  }
}

void loop() {
  // Kosong
}

// Task Timer
void TaskTimer(void *pvParameters) {
  for (;;) {
    Serial.println("Menunggu 5 detik...");
    vTaskDelay(5000 / portTICK_PERIOD_MS);

    Serial.println("Kirim sinyal!");
    xSemaphoreGive(xPakanSemaphore);
  }
}

// Task Servo
void TaskFeeder(void *pvParameters) {
  feederServo.attach(servoPin);
  feederServo.write(0);

  for (;;) {
    if (xSemaphoreTake(xPakanSemaphore, portMAX_DELAY) == pdPASS) {

      Serial.println("Servo aktif!");
      digitalWrite(ledPin, HIGH);

      feederServo.write(180);
      vTaskDelay(1000 / portTICK_PERIOD_MS);

      feederServo.write(0);
      digitalWrite(ledPin, LOW);

      Serial.println("Selesai, standby...");
    }
  }
}
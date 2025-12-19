#include <stdio.h>
#include "pico/stdlib.h"
#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"

// --- Definiciones de la FSM ---
typedef enum {
    STATE_IDLE,
    STATE_READING,
    STATE_ERROR
} SystemState_t;

// --- Globales ---
static QueueHandle_t xDataQueue = NULL;
static SystemState_t xCurrentState = STATE_IDLE;

// --- Tarea de Sensores (Simula lectura de datos) ---
void vSensorTask(void *pvParameters) {
    float sensor_value = 0.0f;
    while (1) {
        if (xCurrentState == STATE_READING) {
            // Simulamos lectura de un sensor
            sensor_value += 1.2f; 
            printf("[SENSOR] Leyendo dato: %.2f\n", sensor_value);
            
            // Enviamos a la cola para Comms
            xQueueSend(xDataQueue, &sensor_value, 0);
            
            xCurrentState = STATE_IDLE; // Volvemos a esperar
        }
        vTaskDelay(pdMS_TO_TICKS(1000)); // Esperar 1 segundo
    }
}

// --- Tarea de Comunicaciones (Simula salida UART/USB) ---
void vCommsTask(void *pvParameters) {
    float received_data;
    while (1) {
        if (xQueueReceive(xDataQueue, &received_data, portMAX_DELAY) == pdPASS) {
            printf("[COMMS] Transmitiendo al Gateway: DATA=%.2f\n", received_data);
            // Aquí es donde más adelante conectaremos con Linux
        }
    }
}

// --- Tarea de Control (Maneja la FSM) ---
void vControlTask(void *pvParameters) {
    while (1) {
        if (xCurrentState == STATE_IDLE) {
            xCurrentState = STATE_READING;
        }
        vTaskDelay(pdMS_TO_TICKS(2000)); // Disparamos lectura cada 2s
    }
}

int main() {
    stdio_init_all();
    printf("--- Iniciando Sistema de Telemetría RTOS ---\n");

    xDataQueue = xQueueCreate(10, sizeof(float));

    if (xDataQueue != NULL) {
        xTaskCreate(vSensorTask, "Sensor", 256, NULL, 2, NULL);
        xTaskCreate(vCommsTask, "Comms", 256, NULL, 1, NULL);
        xTaskCreate(vControlTask, "Control", 256, NULL, 3, NULL);

        vTaskStartScheduler();
    }

    while (1); // Nunca debería llegar aquí
}
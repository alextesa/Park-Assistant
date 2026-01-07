#include <Arduino.h>
#include <WiFi.h>
#include "leds.h"
#include "distance.h"
#include "web.h"
#include "pir.h"
#include "debug.h"

/* ====== PINES ====== */
#define PIR_PIN 33       // GPIO RTC para AM312

// Intervalo de lectura
unsigned long lastDistanceCheck = 0;
const unsigned long distanceInterval = 200; // ms

// Control de movimiento
unsigned long lastMotionTime = 0;
unsigned long sleepTimeoutMs() {
    return (unsigned long)sleepTimeoutSec * 1000;
}

// Variables web
extern int distOff;
extern int gMin;
extern int gMax;
extern int yMin;
extern int yMax;
extern int rMax;
extern bool debugMode;


// Web
extern void updateCurrentDistance(long distance);

void setup() {
    Serial.begin(115200);
    delay(500);

    debugInit();
    debugPrint("Parking Assistant boot");
    
    ledsInit();
    ledsSetOff();

    distanceInit();

    pinMode(BUTTON_PIN, INPUT_PULLUP);

    // PIR
    pirInit(PIR_PIN);
    pirEnableWakeup();

    lastMotionTime = millis(); // evita dormir al arrancar

    if (debugMode) {
        debugPrint("Debug mode activo");
    }
}

void loop() {

    // Si hay movimiento, resetea temporizador
    if (pirMotionDetected()) {
        lastMotionTime = millis();
    }

    // Botón WiFi
    if (digitalRead(BUTTON_PIN) == LOW && !webIsActive()) {
        debugPrint("Botón WiFi presionado, iniciando punto de acceso...");
        webInit();
    }

    webLoop();

    // Lectura distancia
    if (millis() - lastDistanceCheck >= distanceInterval) {
        lastDistanceCheck = millis();
        long distance = readDistance();

        updateCurrentDistance(distance);

/*         if (debugMode) {
            debugPrint("Distancia: ");
            debugPrint(String(distance));
            debugPrint(" cm");
        } */ //Quita esto si es necesario hacer debug de la distancia.

        // LEDs
        if (distance <= 0 || distance >= distOff) {
            ledsSetOff();
        } else if (distance >= gMin && distance <= gMax) {
            ledsSetGreen();
        } else if (distance >= yMin && distance <= yMax) {
            ledsSetYellow();
        } else if (distance < rMax) {
            ledsSetRed();
        }
    }

// Deep sleep por inactividad (SOLO si la web NO está activa)
if (!webIsActive() && millis() - lastMotionTime > sleepTimeoutMs()) {
    ledsSetOff();
    debugPrint("Entrando en deep sleep...");
    delay(100);
    esp_deep_sleep_start();
}
}  
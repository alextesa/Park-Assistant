#pragma once
#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include <Preferences.h>

/* ====== PINES ====== */
#define LED_PIN      19
#define BUTTON_PIN   21
  

/* ====== LEDS ====== */
#define NUM_LEDS 28

/* ====== WIFI ====== */
#define WIFI_SSID "Skynet_IoT"
#define WIFI_PASS "Redkasa01!!"

// Variables externas (para main.cpp si necesitas leerlas)
extern int distOff, gMin, gMax, yMin, yMax, rMax;
extern bool debugMode;      // solo afecta distancia
extern int wifiTimeout;     // en segundos
extern int sleepTimeoutSec; // en segundos

void webInit();
void webLoop();
bool webIsActive();

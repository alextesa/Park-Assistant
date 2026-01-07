#include <WiFi.h>
#include <WebServer.h>
#include <Preferences.h>
#include "web.h"
#include "debug.h"

WebServer server(80);
Preferences prefs;

bool wifiActive = false;
bool debugMode = false; // default apagado
int wifiTimeout = 60;   // default 60 segundos
int sleepTimeoutSec = 20;   // default 20 segundos
unsigned long wifiStart = 0;

/* Distancias editables */
int distOff = 100;
int gMin = 60;
int gMax = 100;
int yMin = 15;
int yMax = 60;
int rMax = 15;

// Variable para debug / web
long currentDistance = 0;

// ----------------- HANDLERS -----------------

void handleRoot() {
    String html =
        "<h2>Parking Assistant</h2>"
        "<form action='/save'>"
        "Off <input name='off' value='" + String(distOff) + "'><br>"
        "Green Max <input name='gmax' value='" + String(gMax) + "'><br>"
        "Green Min <input name='gmin' value='" + String(gMin) + "'><br>"
        "Yellow Max <input name='ymax' value='" + String(yMax) + "'><br>"
        "Yellow Min <input name='ymin' value='" + String(yMin) + "'><br>"
        "Red Max <input name='rmax' value='" + String(rMax) + "'><br>"
        "Wi-Fi Timeout (s) <input name='wtimeout' value='" + String(wifiTimeout) + "'><br>"
        "Deep Sleep Timeout (s) <input name='sleep' value='" + String(sleepTimeoutSec) + "'><br>"
        "Debug Mode <input type='checkbox' name='debug' " + String(debugMode ? "checked" : "") + "><br><br>"
        "<input type='submit' value='Save'>"
        "</form>";

    // Distancia en tiempo real SIN refrescar página
    html += "<h3>Distancia actual: <span id='dist'>---</span> cm</h3>";

    html += R"rawliteral(
        <script>
        setInterval(() => {
        fetch('/distance')
            .then(r => r.text())
            .then(d => {
            document.getElementById('dist').innerText = d;
            });
        }, 500);
        </script>
        )rawliteral";



            html +=
        "<h3>Debug</h2>"
        "<pre id='log'></pre>";

        html += R"rawliteral(
        <script>
        setInterval(() => {
        fetch('/debug')
            .then(r => r.text())
            .then(t => {
            document.getElementById('log').innerText = t;
            });
        }, 1000);
        </script>
        )rawliteral";

        server.send(200, "text/html", html);

}

void handleSave() {
    // Distancias
    distOff = server.arg("off").toInt();
    gMin    = server.arg("gmin").toInt();
    gMax    = server.arg("gmax").toInt();
    yMin    = server.arg("ymin").toInt();
    yMax    = server.arg("ymax").toInt();
    rMax    = server.arg("rmax").toInt();

    // Timeout Wi-Fi (mínimo 60s)
    int t = server.arg("wtimeout").toInt();
    if (t < 60) t = 60;
    wifiTimeout = t;

    // Deep sleep timeout (mínimo 15s)
    int s = server.arg("sleep").toInt();
    if (s < 15) s = 15;
    sleepTimeoutSec = s;


    // Debug Mode
    debugMode = server.hasArg("debug");

    // Guardar en Preferences
    prefs.begin("dist", false);
    prefs.putInt("off", distOff);
    prefs.putInt("gmin", gMin);
    prefs.putInt("gmax", gMax);
    prefs.putInt("ymin", yMin);
    prefs.putInt("ymax", yMax);
    prefs.putInt("rmax", rMax);
    prefs.putInt("wifi_timeout", wifiTimeout);
    prefs.putInt("sleep_timeout", sleepTimeoutSec);
    prefs.putBool("debug", debugMode);
    prefs.end();

    String html =
        "<h2>Saved!</h2>"
        "<p>Redirigiendo a la pagina principal en 5 segundos...</p>"
        "<meta http-equiv='refresh' content='5;url=/' />";

    server.send(200, "text/html", html);
}

// Endpoint SOLO para la distancia
void handleDistance() {
    server.send(200, "text/plain", String(currentDistance));
}

void handleDebug() {
    server.send(200, "text/plain", debugGetLog());
}

// ----------------- WEB INIT -----------------

void webInit() {
    debugPrint("Activando WiFi...");
    WiFi.begin(WIFI_SSID, WIFI_PASS);
    Serial.print("Conectando a WiFi");

    int retry = 0;
    while (WiFi.status() != WL_CONNECTED && retry < 20) {
        delay(500);
        Serial.print(".");
        retry++;
    }

    if (WiFi.status() == WL_CONNECTED) {
        debugPrint(" ");
        Serial.print("WiFi Conectado! IP: ");
        debugPrint(WiFi.localIP().toString());
        wifiActive = true;
        wifiStart = millis();

        String mac = WiFi.macAddress();
        debugPrint("MAC del ESP32: " + mac);

        // Cargar valores guardados
        prefs.begin("dist", true);
        distOff = prefs.getInt("off", distOff);
        gMin = prefs.getInt("gmin", gMin);
        gMax = prefs.getInt("gmax", gMax);
        yMin = prefs.getInt("ymin", yMin);
        yMax = prefs.getInt("ymax", yMax);
        rMax = prefs.getInt("rmax", rMax);
        wifiTimeout = prefs.getInt("wifi_timeout", wifiTimeout);
        if (wifiTimeout < 60) wifiTimeout = 60;
        sleepTimeoutSec = prefs.getInt("sleep_timeout", sleepTimeoutSec);
        if (sleepTimeoutSec < 15) sleepTimeoutSec = 15;
        debugMode = prefs.getBool("debug", debugMode);
        prefs.end();

        server.on("/", handleRoot);
        server.on("/save", handleSave);
        server.on("/distance", handleDistance);
        server.on("/debug", handleDebug);
        server.begin();
        
    } else {
        debugPrint(" ");
        debugPrint("No se pudo conectar a la WiFi. Presione el botón para reintentar.");
        wifiActive = false;
    }
}

// ----------------- LOOP -----------------

void webLoop() {
    if (wifiActive) {
        server.handleClient();

        if (millis() - wifiStart >= (unsigned long)wifiTimeout * 1000) {
            debugPrint("Apagando Wi-Fi por timeout...");
            WiFi.disconnect(true);
            wifiActive = false;
        }
    }
}

// ----------------- AUX -----------------

bool webIsActive() {
    return wifiActive;
}

// Actualización desde main.cpp
void updateCurrentDistance(long distance) {
    currentDistance = distance;
}



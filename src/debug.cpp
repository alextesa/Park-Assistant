#include "debug.h"
#include "web.h"   // usa debugMode

static String debugLog = "";
#define DEBUG_MAX 2000   // bytes máx en RAM

void debugInit() {
    debugLog.reserve(DEBUG_MAX);
}

void debugPrint(const String &msg) {
    if (!debugMode) return;

    // Si quieres quitar Serial en producción, comenta la línea siguiente
    Serial.println(msg);

    debugLog += msg + "\n";
    if (debugLog.length() > DEBUG_MAX) {
        debugLog.remove(0, debugLog.length() - DEBUG_MAX);
    }
}

String debugGetLog() {
    return debugLog;
}

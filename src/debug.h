#pragma once
#include <Arduino.h>

void debugInit();
void debugPrint(const String &msg);
String debugGetLog();

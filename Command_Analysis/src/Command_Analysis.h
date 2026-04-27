#pragma once
#include <Arduino.h>

namespace commandAnalyzer
{
    void analyser(String command);
    void extractFloatData(String data, int amount);
    void extractIntData(String data, int amount);
    String getDevice();
    String getKey();
    float getFloatData(int i);
    int getIntData(int i);
    void deleteDeviceNameAndKey();
    void checkData();
}
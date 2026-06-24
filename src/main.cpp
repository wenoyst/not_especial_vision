#include <Arduino.h>
#include <ostream>
#include <iostream>

#include "Camera.h"
#include "Led.h"
#include "Utilities.h"
#include "Wifi.h"



char* ssid = "america";
char* password = "dogshits";


Wifi wifizito{ssid, password};





void setup() {

    Serial.begin(115200);

    delay(2000);
    delay(2000);

    Serial.println("System Booting... Serial routed successfully!");
}



void loop() {
    Camera camerazita;

wifizito.scanList();
    wifizito.connectWifi();

wifizito.sendBase64ToGemini(camerazita.takePhoto64());


    delay(100000);

}
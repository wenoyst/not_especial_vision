#include <Arduino.h>
#include <ostream>
#include <iostream>

#include "Camera.h"
#include "Led.h"
#include "Utilities.h"
#include "Wifi.h"
#include "SignInference.h"


char* ssid = "america";
char* password = "dogshits";



Wifi wifizito{ssid, password};





void setup() {
    Serial.begin(115200);
    Serial.println("System Booting... Serial routed successfully!");
}



void loop() {


    wifizito.scanList();
    wifizito.connectWifi();
    Utilities utilities;





    if (Serial.available() > 0) {
        // Ler o prox inteiro do Serial
        int receivedNumber = Serial.parseInt();

        // Desde que não seja zero
        if (receivedNumber != 0)
        {
            Serial.printf("Command received: Switching to Mode %d\n", receivedNumber);

            // Presets
            if (receivedNumber == 1)
            {
                Camera camerazita;
                camerazita.applyVisionMode(MODE_NIGHT_SCAN);
                wifizito.sendStringToTTS(wifizito.sendBase64ToGemini(camerazita.takePhoto64(), utilities.nightPrompt));
            }

            else if (receivedNumber == 2)
            {
                Camera camerazita;
                camerazita.applyVisionMode(MODE_CLOSE_READING);
                wifizito.sendStringToTTS(wifizito.sendBase64ToGemini(camerazita.takePhoto64(), utilities.shortPrompt));
            }

            else if (receivedNumber == 3)
            {
                Camera camerazita;
                camerazita.applyVisionMode(MODE_LANDSCAPE_AMBIENT);
                wifizito.sendStringToTTS(wifizito.sendBase64ToGemini(camerazita.takePhoto64(), utilities.landscapePrompt));
            }

            else if (receivedNumber == 4)
            {
                SignInference detector;
                detector.run();



            }

            else Serial.println("Invalid mode.");
        }
    }





    delay(100000);

}
//
// Created by wenoysd on 01/06/2026.
//

#include "Wifi.h"
#include <WiFi.h>

#include "Utilities.h"


Wifi::Wifi(char* ssid, char* password)
{
   this->password = password;
    this->ssid = ssid;
    Serial.begin(115200);

};

bool Wifi::changePassword(char* password)
{
    this->password = password;
return true;
}

bool Wifi::changeSSID(char* ssid)
{
    this->ssid = ssid;
    return true;
}



bool Wifi::connectWifi()
{
    WiFi.mode(WIFI_STA);
    WiFi.disconnect();

    delay(1000);

    Serial.println();
    Serial.print("Conectando a ");
    Serial.println(ssid);

    WiFi.begin(ssid, password);

    while (WiFi.status() != WL_CONNECTED) {
        delay(500);
        Serial.print(".");
    }

    Serial.println("\nWiFi connected!");
    Serial.print("IP Address: ");
    Serial.println(WiFi.localIP());

    return true;
};

void Wifi::scanList()
{
    // WiFi.scanNetworks will return the number of networks found
    int n = WiFi.scanNetworks();
    Serial.println("Scan done");

    if (n == 0) {
        Serial.println("no networks found");
    } else {
        Serial.print(n);
        Serial.println(" networks found");

        for (int i = 0; i < n; ++i) {
            // Print SSID and RSSI for each network found
            Serial.print(i + 1);
            Serial.print(": ");
            Serial.print(WiFi.SSID(i)); // Network Name
            Serial.print(" (");
            Serial.print(WiFi.RSSI(i)); // Signal Strength (dBm)
            Serial.print(")");
            Serial.println((WiFi.encryptionType(i) == WIFI_AUTH_OPEN) ? " " : "*");
        }
    }
    Serial.println("");
}


const char* gemini_api_key = "AIzaSyA_FTIr8NGIlbSlK_TK66PkdLxvK672JU4";

// Função que pede como requisito uma imagem em base64 para enviar para o gemini

String Wifi::sendBase64ToGemini(String base64ImageString, String Prompt) {
    String response;
    WiFiClientSecure client;
    client.setInsecure(); // pular certificado SSL

    HTTPClient https;

    // https://generativelanguage.googleapis.com/v1beta/models/gemini-1.5-flash-8b:generateContent?key= server supostamente não cheio

    // https://generativelanguage.googleapis.com/v1beta/models/gemini-flash-latest:generateContent?key= server cheio

    String url = "https://generativelanguage.googleapis.com/v1beta/models/gemini-flash-latest:generateContent?key=" + String(gemini_api_key);

    Serial.println("Conectando a API do gemini");

    if (https.begin(client, url)) {

        // 1. dizer para o server que estamos enviando dados json
        https.addHeader("Content-Type", "application/json");

        https.setTimeout(30000);

        // 2. construir a string json parte por parte
        String payload = "{\"contents\":[{\"parts\":[";
        payload += "{\"text\": \"";
        payload += Prompt;
        payload += "\"},";
        payload += "{\"inline_data\":{\"mime_type\":\"image/jpeg\",\"data\":\"" + base64ImageString + "\"}}";
        payload += "]}]}";





        // 3. Send the data
        Serial.println("enviando dados da imagem...");

        int maxRetries = 3;
        int httpResponseCode = -1;

        for (int i = 0; i < maxRetries; i++) {
            Serial.print("Tentativa ");
            Serial.println(i + 1);

            httpResponseCode = https.POST(payload);

            // If it's 200 (Success), break out of the retry loop!
            if (httpResponseCode == 200) {
                break;
            }
            // If it's 503 (Busy) or 429 (Rate Limit), wait and try again
            else if (httpResponseCode == 503 || httpResponseCode == 429) {
                Serial.println("Ocupado, espere alguns segundos");
                delay(5000);
            } else {
                // Some other fatal error, don't retry
                break;
            }
        }

        // Now handle the final result
        if (httpResponseCode == 200) {
            response = https.getString();
        } else {
            Serial.printf("Falha após todas as tentativas. Código de erro: %d\n", httpResponseCode);
            Serial.println(https.getString()); // Print the exact error message
        }


        // 5. Close the connection
        https.end();
    } else {
        Serial.println("Não foi possível se conectar ao server.");
    }

    return response;
}


void Wifi::sendStringToTTS(String response)
{


    Serial.println("\n--- RESPOSTA DO GEMINI ---");
 Serial.println(Utilities::extractCleanText(response));
}

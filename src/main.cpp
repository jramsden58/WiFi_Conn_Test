#include <Arduino.h>
#include <esp_wifi.h>
#include "WiFi.h"

// Replace with your actual network credentials
const char* ssid = "devilboat";
const char* password = "6049324711";

void setup() {
    Serial.begin(115200);
    while (!Serial); 
    delay(2000); 

    Serial.println("Initializing WiFi...");
    WiFi.persistent(false); // Do not write every connection to flash (saves memory wear)
    WiFi.mode(WIFI_STA);
    WiFi.disconnect(true); 
    delay(1000);

    esp_wifi_set_max_tx_power(34); // Lowering power often FIXES connection on S3 DevKits

    WiFi.begin(ssid,password);
   
    int retry_count = 0;
    // Check for IP address instead of status code
    while (WiFi.localIP().toString() == "0.0.0.0" && retry_count < 30) {
        delay(1000);
        Serial.printf("Connecting... (Attempt %d) Status: %d\n", retry_count, WiFi.status());
        retry_count++;
    }

    if (WiFi.status() == WL_CONNECTED) {
        Serial.println("\nConnected successfully!");
        Serial.print("IP Address: ");
        Serial.println(WiFi.localIP());
    } else {
        Serial.printf("\nFailed. Final Status: %d. Check router 2.4GHz settings.\n", WiFi.status());
    }
}
void loop() {
}

#define BLYNK_TEMPLATE_ID "TMPL61Qbac6Kv"
#define BLYNK_TEMPLATE_NAME "Smart Home IoT"
#define BLYNK_AUTH_TOKEN "leUFZcjZ-tnon7aqse-nAt4Eo_sYBAoQ"

#include <WiFi.h>
#include <BlynkSimpleEsp32.h>
#include <DHTesp.h>

#define WIFI_SSID "DUCANK 4050"
#define WIFI_PASS "ducanh113"

#define DHTPin 27         // DHT22 Sensor
#define VentFan 17        // Ventilation Fan
DHTesp dhtSensor;

bool autoFan = true;      // V8

void setup()
{
    Serial.begin(9600);

    dhtSensor.setup(DHTPin, DHTesp::DHT22);       // DHT22
    pinMode(VentFan, OUTPUT);
    digitalWrite(VentFan, LOW);

    Serial.println("Set thanh cong - Bat dau ket noi Wi-Fi...");

    WiFi.begin(WIFI_SSID, WIFI_PASS);
    
    int attempts = 0;
    while (WiFi.status() != WL_CONNECTED) {
        delay(1000);
        Serial.print(".");
        attempts++;
        if (attempts > 20) { // Thử 20 lần (20 giây)
            Serial.println("\nLoi: Khong the ket noi Wi-Fi. Kiem tra SSID/PASS.");
            // Trong môi trường thực tế, bạn có thể muốn reset hoặc thử lại.
            return; // Dừng setup nếu không kết nối được Wi-Fi
        }
    }
    
    Serial.print("\nDa ket noi Wi-Fi! IP Address: ");
    Serial.println(WiFi.localIP());

    Serial.println("Bat dau ket noi den Blynk Server...");
    Blynk.begin(BLYNK_AUTH_TOKEN, WIFI_SSID, WIFI_PASS);

    Serial.println("Da hoan tat ket noi Blynk. Chuong trinh san sang.");
}

// LOOP – HANDLE AUTOMATION
void loop()
{
    Blynk.run();
    
    // READ SENSOR VALUES
    TempAndHumidity data = dhtSensor.getTempAndHumidity();
    float humidity = data.humidity;
    float temperature = data.temperature;

    // SEND SENSOR DATA TO BLYNK APP
    Blynk.virtualWrite(V3, humidity);          // Humidity
    Blynk.virtualWrite(V10, temperature);      // Temperature
  
    if (autoFan) {
        bool fanState = false;
        if (temperature > 30 || humidity > 50) {fanState = true;}

        if (autoFan) {
          digitalWrite(VentFan, fanState); 
          Blynk.virtualWrite(V2, fanState);
        }
    }
}

//  APP → DEVICE (WRITE MANUAL CONTROL)
BLYNK_WRITE(V2) {
    if (!autoFan){
        int state = param.asInt(); 
        digitalWrite(VentFan, state);}
    else {
      Blynk.virtualWrite(V11, "Please disable Auto Fan mode to control Fan manually");
    }
}

//  APP TOGGLES AUTO MODE
BLYNK_WRITE(V8) {
    autoFan = param.asInt();
    Blynk.virtualWrite(V11, "Auto Fan mode is " + String(autoFan ? "ENABLED" : "DISABLED"));
}
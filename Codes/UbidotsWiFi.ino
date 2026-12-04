#include "Ubidots.h"

#define WiFiLED 9
#define PacketLED 11
#define UbiConnectLED 12

const char* UBIDOTS_TOKEN = "BBUS-QBWCgk9s8UnQgXNhhtoVOYdkvU3xI2"; // Tu Token real de Ubidots
const char* WIFI_SSID = "PruebaESP";                      // Tu red Wi-Fi
const char* WIFI_PASS = "axelbebe";                       // Tu contraseña Wi-Fi

Ubidots* ubidots{nullptr};

void setup() {
  Serial.begin(115200);
  pinMode(WiFiLED, OUTPUT);
  pinMode(PacketLED, OUTPUT);
  pinMode(UbiConnectLED, OUTPUT);

  digitalWrite(WiFiLED, HIGH);
  digitalWrite(PacketLED, HIGH);
  digitalWrite(UbiConnectLED, LOW);

  Serial.println("Desconectando de red anterior...");
  WiFi.disconnect();
  delay(1000);

  // Iniciar conexión Wi-Fi
  conectar();
  ubidots = new Ubidots(UBIDOTS_TOKEN, UBI_HTTP);
  ubidots->setDebug(true); // Activa los mensajes detallados en el Monitor Serial
}

void loop() {
  if(WiFi.status() != WL_CONNECTED){
    delay(3000);
    conectar();
  }

  else{
    float value1 = random(0, 9) * 10;
    float value2 = random(0, 9) * 100;
    float value3 = random(0, 9) * 1000;

    // Usa nombres sin espacios para las etiquetas de las variables
    ubidots->add("variable-prueba-1", value1);

    bool bufferSent = false;
    // Envía los datos creando un dispositivo llamado "esp32-pruebas"
    bufferSent = ubidots->send("esp32-Axel");

    if (bufferSent) {
      Serial.println("Values sent by the device");
      digitalWrite(PacketLED, LOW);
      delay(500);
      digitalWrite(PacketLED, HIGH);
      delay(500);
      digitalWrite(PacketLED, LOW);
      delay(500);
      digitalWrite(PacketLED, HIGH);
      delay(500);
      digitalWrite(PacketLED, LOW);
      delay(500);
      digitalWrite(PacketLED, HIGH);
      
    }
    else{
      digitalWrite(UbiConnectLED, LOW);
      delay(500);
      digitalWrite(UbiConnectLED, HIGH);
      delay(500);
      digitalWrite(UbiConnectLED, LOW);
      delay(500);
      digitalWrite(UbiConnectLED, HIGH);
      delay(500);
      digitalWrite(UbiConnectLED, LOW);
      delay(500);
      digitalWrite(UbiConnectLED, HIGH);
    }
    delay(30000);
  }
}

void conectar(){
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  Serial.print("Conectando a Wi-Fi");
  for (int i = 0; i < 10; i++) {
    digitalWrite(WiFiLED, HIGH);
    delay(500);
    digitalWrite(WiFiLED, LOW);
    Serial.print(".");
    delay(500);

    digitalWrite(UbiConnectLED, LOW);
    
    if(WiFi.status() == WL_CONNECTED){
      Serial.println("");
      Serial.println("¡Conectado a la red Wi-Fi!");
      Serial.print("Dirección IP asignada: ");
      Serial.println(WiFi.localIP());
      digitalWrite(UbiConnectLED, HIGH);
      digitalWrite(WiFiLED, LOW);
      break;
    }
  }
  if(WiFi.status() != WL_CONNECTED){
    Serial.println("");
    Serial.println("Internet request timeout");
    digitalWrite(WiFiLED, HIGH);
  }
}

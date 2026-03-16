#include <SoftwareSerial.h>

// RX en pin 8 (conectar al TX del módulo)
// TX en pin 9 (conectar al RX del módulo)
SoftwareSerial esp8266(8, 9); 

// --- COLOCA TUS DATOS AQUÍ ---
const char* ssid = "MERCUSYS_6C1E";
const char* pass = "56432578";

void setup() {
  Serial.begin(9600);
  
  // 1. Sincronización de velocidad
  esp8266.begin(115200); 
  delay(500);
  Serial.println("Configurando velocidad a 9600...");
  esp8266.println("AT+UART_DEF=9600,8,1,0,0");
  delay(1000);
  
  esp8266.begin(9600);
  delay(500);
  
  // 2. Proceso de conexión WiFi
  Serial.println("Poniendo modulo en modo Estacion...");
  esp8266.println("AT+CWMODE=1");
  delay(1000);

  Serial.print("Conectando a: ");
  Serial.println(ssid);

  // Construimos el comando: AT+CWJAP="ssid","pass"
  esp8266.print("AT+CWJAP=\"");
  esp8266.print(ssid);
  esp8266.print("\",\"");
  esp8266.print(pass);
  esp8266.println("\"");
}

void loop() {
  // Todo lo que responda el módulo lo veremos en el Monitor Serie
  if (esp8266.available()) {
    Serial.write(esp8266.read());
  }

  // Todo lo que escribas tú manualmente se enviará al módulo
  if (Serial.available()) {
    esp8266.write(Serial.read());
  }
}

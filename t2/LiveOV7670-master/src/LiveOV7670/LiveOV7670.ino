#include "setup.h"
#include "CameraOV7670.h"

// Referencias a lo que está en el otro archivo
extern CameraOV7670 camera; 
extern void sendGrayscaleToESP(); 

const char* HOST_IP = "192.168.1.119";
const int PIN_PULSADOR = 13;
void setup() {
  // 1. Iniciamos Serial PRIMERO para poder ver el diagnóstico
  Serial.begin(115200);
  delay(500);
  Serial.println(F("\n--- INICIANDO SISTEMA ---"));

  // 2. Iniciamos Cámara
  if (!camera.init()) {
    Serial.println(F("ERROR: Camara no detectada"));
    pinMode(13, OUTPUT);
    while(1) { digitalWrite(13, !digitalRead(13)); delay(100); }
  }
  Serial.println(F("Camara OK"));

  // 3. Prueba de comunicación con el ESP
  // Limpiamos el buffer
  while(Serial.available()) Serial.read();

  Serial.println(F("Probando ESP8266 (AT)..."));
  Serial.println(F("AT")); // Enviamos el comando al ESP
  
  // 4. Bucle pequeño para LEER la respuesta del ESP
  unsigned long timeout = millis();
  while (millis() - timeout < 2000) {
    if (Serial.available()) {
      char c = Serial.read();
      // Esto imprimirá lo que el ESP responda (debería ser OK)
    }
  }
  
  pinMode(PIN_PULSADOR, INPUT);
}

void loop() {
  if (digitalRead(PIN_PULSADOR) == HIGH) {
    ejecutarProceso();
    while(digitalRead(PIN_PULSADOR) == HIGH); // Esperar a que sueltes el botón
    delay(500);
  }
}

void ejecutarProceso() {
  Serial.println(F("AT")); 
  
  unsigned long t = millis();
  while (millis() - t < 1000) {
    if (Serial.available()) {
      // Si el ESP8266 responde CUALQUIER COSA, el LED 13 brillará
      digitalWrite(13, HIGH); 
      char c = Serial.read(); 
    }
  }
  digitalWrite(13, LOW);
}

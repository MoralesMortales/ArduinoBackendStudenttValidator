#include "setup.h"

int pulsador = 13;
int ledGood = 10;
//int ledBad = 11;

void setup() {
  // IMPORTANTE: Serial.begin se maneja dentro de initializeScreenAndCamera
  CLKPR = 0x80; 
  CLKPR = 0; 
  
  pinMode(pulsador, INPUT);
  pinMode(ledGood, OUTPUT);
  //pinMode(ledBad, OUTPUT);

  initializeScreenAndCamera();
}

void loop() {
  // Si el pulsador NO está presionado (LOW), procesa el frame
  // (Según tu lógica: presionado = HIGH = solo LEDs, no presionado = procesar)
  if (digitalRead(pulsador) == HIGH){
    digitalWrite(ledGood, HIGH);
    //digitalWrite(ledBad, LOW);
  } else {
    digitalWrite(ledGood, LOW);
    //digitalWrite(ledBad, HIGH);
  }
      processFrame(); // Llama a la captura y envío WiFi

}

#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>

ESP8266WebServer server(80);

// Definición de Pines
const int LED_VERDE = 1;    
const int LED_AMARILLO = 3; 
const int LED_ROJO = 2;     
const int BOTON = 0;        

bool wifiActivo = false;
unsigned long tiempoInicioWifi = 0;
const long duracionWifi = 30000; // 30 segundos en milisegundos

// Función para controlar LEDs considerando lógica invertida (Común en ESP8266)
// Si tus LEDs funcionan al revés, cambia HIGH por LOW aquí.
void setLeds(bool verde, bool amarillo, bool rojo) {
  digitalWrite(LED_VERDE, verde ? LOW : HIGH);    // LOW suele encender el LED
  digitalWrite(LED_AMARILLO, amarillo ? LOW : HIGH);
  digitalWrite(LED_ROJO, rojo ? LOW : HIGH);
}

void apagarWiFi() {
  WiFi.softAPdisconnect(true);
  WiFi.mode(WIFI_OFF);
  wifiActivo = false;
  setLeds(true, false, false); // Volver a Verde (Reposo)
  Serial.println("WiFi Apagado - Modo Reposo");
}

void handlePost() {
  if (server.hasArg("plain")) {
    // Feedback de recepción: parpadeo rápido
    for(int i = 0; i < 3; i++) {
      setLeds(false, true, false); delay(100);
      setLeds(false, false, false); delay(100);
    }
    server.sendHeader("Access-Control-Allow-Origin", "*");
    server.send(200, "application/json", "{\"status\":\"ok\"}");
    
    delay(500);
    apagarWiFi(); 
  }
}

void setup() {
  pinMode(LED_VERDE, OUTPUT);
  pinMode(LED_AMARILLO, OUTPUT);
  pinMode(LED_ROJO, OUTPUT);
  pinMode(BOTON, INPUT_PULLUP);

  WiFi.mode(WIFI_OFF);
  setLeds(true, false, false); // Iniciar solo con Verde
}

void loop() {
  // Manejo del servidor si el WiFi está activo
  if (wifiActivo) {
    server.handleClient();

    // Lógica de temporizador: Apagar tras 30 segundos
    if (millis() - tiempoInicioWifi >= duracionWifi) {
      apagarWiFi();
    }
  }

  // Si presionas el botón y el WiFi está apagado
  if (digitalRead(BOTON) == LOW && !wifiActivo) {
    delay(50); // Debounce
    
    setLeds(false, true, false); // Encender solo Amarillo
    
    WiFi.mode(WIFI_AP);
    WiFi.softAPConfig(IPAddress(192,168,4,1), IPAddress(192,168,4,1), IPAddress(255,255,255,0));
    WiFi.softAP("UGMA_REGISTRO", "12345678");
    
    server.on("/identificar", HTTP_POST, handlePost);
    server.begin();
    
    wifiActivo = true;
    tiempoInicioWifi = millis(); // Guardar el momento en que se encendió
    
    // Esperar a que se suelte el botón para no repetir
    while(digitalRead(BOTON) == LOW); 
  }
}

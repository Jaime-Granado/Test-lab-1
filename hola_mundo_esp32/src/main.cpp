#include <Arduino.h>
#include <OneWire.h>
#include <DallasTemperature.h>

const uint8_t PIN_SENSOR = 4;          // DQ del DS18B20
const uint8_t PIN_LED = 26;            // LED con resistencia de 220 ohm
const float UMBRAL_C = 28.0;           // Umbral en grados C
const unsigned long PERIODO_MS = 1000; // Una lectura por segundo

OneWire bus(PIN_SENSOR);
DallasTemperature sensor(&bus);

unsigned long tAnterior = 0;

void setup() {
  Serial.begin(115200);
  pinMode(PIN_LED, OUTPUT);
  digitalWrite(PIN_LED, LOW);           // El LED empieza apagado
  sensor.begin();
  Serial.println("DS18B20 listo");
}

void loop() {
  if (millis() - tAnterior >= PERIODO_MS) {
    tAnterior = millis();

    sensor.requestTemperatures();                  // Lanza la conversion
    float temperatura = sensor.getTempCByIndex(0); // Sensor numero 0 del bus

    if (temperatura == DEVICE_DISCONNECTED_C) {
      // Si la lectura falla, el LED se apaga: sin un dato valido no se puede
      // afirmar que se supera el umbral, asi que no se da una alarma falsa.
      Serial.println("Error: sensor no detectado. Revisa el cableado  ->  LED apagado");
      digitalWrite(PIN_LED, LOW);
      return;
    }

    Serial.print("Temperatura: ");
    Serial.print(temperatura, 2);
    Serial.print(" C  ->  LED ");

    // El LED se enciende solo si la temperatura supera el umbral
    if (temperatura > UMBRAL_C) {
      digitalWrite(PIN_LED, HIGH);
      Serial.println("ENCENDIDO");
    } else {
      digitalWrite(PIN_LED, LOW);
      Serial.println("apagado");
    }
  }
}

/*
  Prueba de sensor FSR402
  Arduino Mega 2560

  Conexion recomendada:
  5V ---- FSR402 ---- A0 ---- Resistencia ---- GND

  Probar resistencias:
  10k, 47k, 100k
*/

const int pinFSR = A0;

const int numMuestras = 20;
const int delayEntreMuestras = 5;

void setup() {
  Serial.begin(115200);
  Serial.println("Prueba FSR402");
  Serial.println("Valor crudo | Voltaje estimado");
  Serial.println("--------------------------------");
}

void loop() {
  long suma = 0;

  for (int i = 0; i < numMuestras; i++) {
    suma += analogRead(pinFSR);
    delay(delayEntreMuestras);
  }

  float lecturaPromedio = suma / float(numMuestras);
  float voltaje = lecturaPromedio * (5.0 / 1023.0);

  Serial.print("FSR: ");
  Serial.print(lecturaPromedio);

  Serial.print(" | Voltaje: ");
  Serial.print(voltaje, 3);
  Serial.println(" V");

  delay(100);
}
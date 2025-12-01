#include <Arduino.h>
#include "Thermistor.h"

Thermistor therm(50000, 47000, 3950, 10);

void setup() {
  Serial.begin(9600);

  Serial.println("Starting...");
}

void loop() {
  int adcValue = analogRead(A0);

  double T_C = therm.getTemperature(adcValue, 'C');

  Serial.print(T_C);
  Serial.println(" °C");

  delay(5000);
}

# Thermistor Library

A lightweight C++ library for calculating temperature from an **NTC** thermistor using the Beta Model method. This library converts ADC readings from a voltage divider into accurate temperature values in Kelvin, Celsius, or Fahrenheit.

## Features

-   Supports NTC thermistors with the Beta equation.
    
-   Converts raw ADC readings into resistance and temperature.
    
-   Returns temperature in Kelvin (K), Celsius (°C), or Fahrenheit (°F).
    
-   Configurable ADC resolution and supply voltage.
    

## Installation

Include the `Thermistor` class in your project:

`#include  "Thermistor.h"` 

No additional dependencies are required.

## Usage

### Create a Thermistor Object

```cpp
// Parameters: Rref (Ohms), R0 (Ohms), Beta (K), ADC bits, Vcc (V), T0 (K)
Thermistor thermistor(10000, 10000, 3950, 10, 5, 298.15);
```

-   `Rref` – Fixed reference resistor in the voltage divider.
    
-   `R0` – Thermistor resistance at reference temperature `T0` (usually 25°C).
    
-   `Beta` – Beta constant of the thermistor.
    
-   `samplingBitsNumber` – ADC resolution in bits (default: 10 bits).
    
-   `Vcc` – Supply voltage (default: 5 V).
    
-   `T0` – Reference temperature in Kelvin (default: 298.15 K / 25°C).
    

### Read Temperature from ADC

```cpp
double adcReading = 512; // Example ADC value
double tempC = thermistor.getTemperature(adcReading, 'C'); // Celsius
double tempK = thermistor.getTemperature(adcReading, 'K'); // Kelvin
double tempF = thermistor.getTemperature(adcReading, 'F'); // Fahrenheit
```

-   `adc` – Raw ADC reading (range depends on ADC resolution).
    
-   `unit` – Temperature unit:
    
    -   `'K'` – Kelvin
        
    -   `'C'` – Celsius
        
    -   `'F'` – Fahrenheit
        
## Wiring

![Wiring](https://github.com/user-attachments/assets/3c48ad90-7014-436b-a97a-3472ceebaf2f)

## Example

```cpp
#include  <Arduino.h>
#include  "Thermistor.h"

Thermistor  therm(50000, 47000, 3950, 10);

void  setup() {
	Serial.begin(9600);
	Serial.println("Starting...");
}

void  loop() {
	int  adcValue  =  analogRead(A0);
	double  T_C  =  therm.getTemperature(adcValue, 'C');
	Serial.print(T_C);
	Serial.println(" °C");
	delay(5000);
}
```

## Notes

-   Ensure `Rref` and `R0` match your circuit and thermistor specifications.
    
-   The library uses the **Beta Model**, which is accurate for typical NTC thermistors.
    
-   For higher accuracy at extreme temperatures, consider using the Steinhart-Hart model.

## Credits

Created by Samuel L., IT Student at Charles De Fouclaud (Nancy, France)

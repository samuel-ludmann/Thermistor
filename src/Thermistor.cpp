#include <math.h>
#include "Thermistor.h"

// Constructor
Thermistor::Thermistor(double Rref, double R0, double Beta, unsigned samplingBitsNumber,
                       double Vcc, double T0)
    : Rref(Rref), R0(R0), Beta(Beta), samplingBitsNumber(samplingBitsNumber), Vcc(Vcc), T0(T0) {}

// Returns the temperature.
// Parameter unit: 'K' = Kelvin, 'C' = Celsius, 'F' = Fahrenheit
double Thermistor::getTemperature(double adc, char unit)
{
    // Compute the temperature in Kelvin using the Beta model and the ADC reading
    double k = (1 / ( (1 / T0) + (1 / Beta) *
                      log((R0 * (((pow(2, samplingBitsNumber) - 1) / adc) - 1)) / Rref) ));

    switch (unit)
    {
    case 'C':  // Convert to Celsius
        return k - ZERO_CELSIUS;

    case 'F':  // Convert to Fahrenheit
        return (9.0 / 5.0) * (k - ZERO_CELSIUS) + 32;

    default:   // Default: Kelvin
        return k;
    }
}

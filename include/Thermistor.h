const double ZERO_CELSIUS = 273.15;   // Constant used to convert Kelvin to Celsius (0 °C = 273.15 K)

class Thermistor
{
private:
    double Rref;                 // Reference (fixed) resistor used in the voltage divider (Ohms)
    double R0;                   // Thermistor resistance at the reference temperature T0 (Ohms), typically at 25°C
    double Beta;                 // Beta constant of the thermistor (Kelvin), describes exponential resistance/temperature behavior
    double T0;                   // Reference temperature (Kelvin) at which R0 is specified, typically 298.15 K (25°C)
    double Vcc;                  // Supply voltage (Volts) used by the voltage divider and ADC reference
    unsigned samplingBitsNumber; // ADC resolution (# of bits), used to compute ADC maximum value (e.g., 10 bits → 0–1023)

public:
    /**
     * @brief Construct a new Thermistor object using the Beta Model Method.
     *
     * @param Rref  Value of the fixed reference resistor in the voltage divider (Ohms).
     * @param R0    Thermistor resistance at the reference temperature T0 (Ohms).
     * @param Beta  Thermistor Beta coefficient (Kelvin).
     * @param samplingBitsNumber ADC resolution in bits (default = 10 bits → 0–1023 range).
     * @param Vcc   Supply voltage for the divider and/or ADC (default = 5 V).
     * @param T0    Reference temperature in Kelvin, typically 298.15 K (25 °C). 
     */
    Thermistor(double Rref, double R0, double Beta, unsigned samplingBitsNumber = 10,
               double Vcc = 5, double T0 = 298.15);

    /**
     * @brief Computes the thermistor temperature from an ADC reading.
     *
     * This function:
     *  1. Converts the ADC value into the thermistor resistance using the voltage-divider formula.
     *  2. Applies the Beta equation to compute the temperature in Kelvin.
     *  3. Converts the temperature to the requested unit ('K', 'C', or 'F').
     *
     * @param adc   Raw ADC reading (range depends on samplingBitsNumber, e.g., 0–1023 for 10 bits).
     * @param unit  Temperature unit to return:
     *                'K' = Kelvin (default)
     *                'C' = Celsius
     *                'F' = Fahrenheit
     *
     * @return Temperature in the requested unit as a double.
     */
    double getTemperature(double adc, char unit = 'K');
};

#include <stdint.h>
#include <stdio.h>

int main(void)
{
    //* Used sensor: DHT11 (MODULE)
    //* Temp range --> 0 - 50C (+- 2C)
    //* Humidity range --> 20 - 80% (+- 5%)
    //* Reading range --> 1Hz (once a second)

    //* Module comes with resistor included despite of the sensor itself which has 4 pins!

    //* For connection CN7 was used
    //* GND(-) is connected to --> P22
    //* VCC(+) is connected to 3.3V --> P16
    //* Data pin (OUT) is connected to --> CN7 P28 --> GPIO A0

    

    while (1)
        ;
}

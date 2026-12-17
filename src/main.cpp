#include <Arduino.h>
#include "light.h"

Light light;

void setup()
{

    light.setLightThreshold(500);
    light.setAutoOpen(true);
}

void loop()
{
    delay(1);
}

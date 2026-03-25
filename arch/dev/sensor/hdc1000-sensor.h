#ifndef HDC1000_SENSOR_H_
#define HDC1000_SENSOR_H_

#include "lib/sensors.h"

extern const struct sensors_sensor hdc_1000_sensor;

/* Tipos de lectura */
#define HDC1000_SENSOR_TYPE_TEMP 0
#define HDC1000_SENSOR_TYPE_HUM  1

#endif /* HDC1000_SENSOR_H_ */
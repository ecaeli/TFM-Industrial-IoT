#include "contiki.h"
#include "lib/sensors.h"
#include "hdc1000-sensor.h"
#include "board-i2c.h"
#include <stdint.h>

/* Dirección I2C para HDC1000/2080 en LPSTK */
#define HDC1000_I2C_ADDRESS    0x40

/* Registros de datos */
#define HDC1000_REG_TEMP       0x00
#define HDC1000_REG_HUM        0x01
#define HDC1000_REG_CONFIG     0x02

/*---------------------------------------------------------------------------*/
static int
value(int type)
{
  uint8_t res[2];
  uint16_t raw_val;

  if(type == HDC1000_SENSOR_TYPE_TEMP) {
    /* Leer 2 bytes desde el registro de temperatura */
    if(board_i2c_write_read_single(HDC1000_I2C_ADDRESS, HDC1000_REG_TEMP, res, 2)) {
      raw_val = (res[0] << 8) | res[1];
      /* Conversión a miligrados Celsius: (raw / 65536) * 165 - 40 */
      int32_t temp = ((int32_t)raw_val * 165000 / 65536) - 40000;
      return (int)temp;
    }
  } else if(type == HDC1000_SENSOR_TYPE_HUM) {
    if(board_i2c_write_read_single(HDC1000_I2C_ADDRESS, HDC1000_REG_HUM, res, 2)) {
      raw_val = (res[0] << 8) | res[1];
      /* Conversión a humedad relativa: (raw / 65536) * 100 */
      return (int)((uint32_t)raw_val * 100 / 65536);
    }
  }
  return 0;
}
/*---------------------------------------------------------------------------*/
static int
configure(int type, int value)
{
  switch(type) {
    case SENSORS_HW_INIT:
      /* Inicializar el bus I2C */
      board_i2c_wakeup();
      return 1;
    case SENSORS_ACTIVE:
      /* En el LPSTK, activamos el sensor antes de leer */
      if(value) {
        board_i2c_wakeup();
      } else {
        /* Opcional: poner en modo sleep si es necesario */
      }
      return 1;
  }
  return 0;
}
/*---------------------------------------------------------------------------*/
static int
status(int type)
{
  return 1;
}
/*---------------------------------------------------------------------------*/
SENSORS_SENSOR(hdc_1000_sensor, "HDC1000", value, configure, status);
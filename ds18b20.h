#ifndef __DS18B20_H__
#define __DS18B20_H__


typedef enum{
    DS_RESOLUTION_9B =  0b00011111,
    DS_RESOLUTION_10B = 0b00111111,
    DS_RESOLUTION_11B = 0b01011111,
    DS_RESOLUTION_12B = 0b01111111,
    DS_RESOLUTION__ERROR = 0
}DS_SET_RESOLUTION_TYPE;


void ds_set_resolution(DS_SET_RESOLUTION_TYPE set);

DS_SET_RESOLUTION_TYPE ds_get_resolution();

void ds_start_conversion();

float ds_read_temperature_celsius();

#endif

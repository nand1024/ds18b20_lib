#include <stdint.h>
#include "one_wire.h"
#include "ds18b20.h"
#include "one_wire_port.h"
#include <stdio.h>


#define DS_CMD_SEARCH_ROM           0xF0
#define DS_CMD_READ_ROM             0x33
#define DS_CMD_MATCH_ROM            0x55
#define DS_CMD_SKIP_ROM             0xCC
#define DS_CMD_ALARM_SEARCH         0xEC
#define DS_CMD_CONVERT_T            0x44
#define DS_CMD_WRITE_SCRATCHPAD     0x4E
#define DS_CMD_READ_SCRATCHPAD      0xBE
#define DS_CMD_COPY_SCRATCHPAD      0x48
#define DS_CMD_RECALL_E             0xB8
#define DS_CMD_READ_POWER_SUPPLY    0xB4


uint8_t ds_calc_crc8(uint8_t *data, uint8_t size)
{
    uint8_t crc = 0;

    for (uint8_t i = 0; i < size; i++) {
        uint8_t inbyte = data[i];
        for (uint8_t x = 0; x < 8; x++) {
            uint8_t mix = (crc ^ inbyte) & 0x01;
            crc >>= 1;
            if (mix) crc ^= 0x8C;
                inbyte >>= 1;
            }
        }

    return crc;
}

void ds_set_resolution(DS_SET_RESOLUTION_TYPE set)
{
    uint8_t config_byte;

    if (!(set == DS_RESOLUTION_9B ||
        set == DS_RESOLUTION_10B ||
        set == DS_RESOLUTION_11B ||
        set == DS_RESOLUTION_12B)) {
        return;
    }

    config_byte = set;

    uint8_t cmd_flow[] = {
            DS_CMD_SKIP_ROM,
            DS_CMD_WRITE_SCRATCHPAD,
            0,
            0,
            config_byte,
    };

    one_wire_reset_pulse();
    one_wire_write(cmd_flow, sizeof(cmd_flow));

    cmd_flow[0] = DS_CMD_SKIP_ROM;
    cmd_flow[1] = DS_CMD_COPY_SCRATCHPAD;

    one_wire_reset_pulse();
    one_wire_write(cmd_flow, 2);

    WIRE_WAIT_US(15000);
}

DS_SET_RESOLUTION_TYPE ds_get_resolution()
{
    uint8_t res;
    uint8_t read_bytes[9];
    uint8_t cmd_flow[] = {
            DS_CMD_SKIP_ROM,
            DS_CMD_READ_SCRATCHPAD,
    };

    one_wire_reset_pulse();
    one_wire_write(cmd_flow, sizeof(cmd_flow));
    one_wire_read(read_bytes, sizeof(read_bytes));

    switch(read_bytes[4]) {
    case DS_RESOLUTION_9B:
    case DS_RESOLUTION_10B:
    case DS_RESOLUTION_11B:
    case DS_RESOLUTION_12B:
        res = read_bytes[4];
        break;
    default:
        res = DS_RESOLUTION__ERROR;
        break;
    }
    return res;
}

void ds_start_conversion()
{
    uint8_t cmd_flow[] = {
            DS_CMD_SKIP_ROM,
            DS_CMD_CONVERT_T,
    };

    one_wire_reset_pulse();
    one_wire_write(cmd_flow, sizeof(cmd_flow));
}

float ds_read_temperature_celsius()
{
    uint8_t crc;
    uint16_t temp;
    float res = 0;

    uint8_t read_bytes[9];

    uint8_t cmd_flow[] = {
            DS_CMD_SKIP_ROM,
            DS_CMD_READ_SCRATCHPAD,
    };

    if(one_wire_reset_pulse() == 0) {

        one_wire_write(cmd_flow, sizeof(cmd_flow));
        one_wire_read(read_bytes, sizeof(read_bytes));

        crc = ds_calc_crc8(read_bytes, 8);

        if (crc == read_bytes[8]) {
            temp = read_bytes[1];
            temp <<= 8;
            temp |= read_bytes[0];
            if ((read_bytes[1] & 0xf0) == 0xf0) {
                temp = ~temp + 1;
                res = temp >> 4;
                res += 0.0625 * (temp & 0x0f);
                res = -res;
            } else {
                res = temp >> 4;
                res += 0.0625 * (temp & 0x0f);
            }
        } else {
            res = -9999;
        }
    } else {
        res = -999;
    }
    return res;
}


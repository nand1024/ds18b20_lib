#include <stdint.h>
#include "one_wire_port.h"

uint8_t one_wire_reset_pulse()
{
    uint8_t res;
    WIRE_LINE_DOWN();
    WIRE_WAIT_US(480);
    WIRE_LINE_UP();
    WIRE_WAIT_US(70);
    res = WIRE_LINE_GET_STATE();
    WIRE_WAIT_US(410);
    return res;
}

void one_wire_write(uint8_t *data, uint8_t size)
{
    for (uint8_t i = 0; i < size; i++) {
        for (uint8_t x = 0; x < 8; x++) {
            if (data[i] & (1 << x)) {
                WIRE_LINE_DOWN();
                WIRE_WAIT_US(2);
                WIRE_LINE_UP();
                WIRE_WAIT_US(65);
            } else {
                WIRE_LINE_DOWN();
                WIRE_WAIT_US(65);
                WIRE_LINE_UP();
                WIRE_WAIT_US(2);
            }
        }
    }
}

void one_wire_read(uint8_t *data, uint8_t size)
{
    uint8_t rec_byte;
    for (uint8_t i = 0; i < size; i++) {
        rec_byte = 0;
        for (uint8_t x = 0; x < 8; x++) {
            WIRE_LINE_DOWN();
            WIRE_WAIT_US(2);
            WIRE_LINE_UP();
            WIRE_WAIT_US(6);
            if (WIRE_LINE_GET_STATE()) {
                rec_byte |= (1 << x);
            }
            WIRE_WAIT_US(65);
        }
        data[i] = rec_byte;
    }
}

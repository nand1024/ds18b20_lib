#ifndef __ONE_WIRE_H__
#define __ONE_WIRE_H__

#include <stdint.h>

uint8_t one_wire_reset_pulse();
void one_wire_write(uint8_t *data, uint8_t size);
void one_wire_read(uint8_t *data, uint8_t size);

#endif

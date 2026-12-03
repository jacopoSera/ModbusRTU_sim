#ifndef __SLAVE_REGISTERS_DEF_H
#define __SLAVE_REGISTERS_DEF_H

#include "modbus-rtu.h"


#define INPUT_BITS_MAX          5
#define BITS_MAX                5
#define INPUT_REGISTERS_MAX     5
#define HOLDING_REGISTERS_MAX   5


int InitModbusMapping(modbus_mapping_t** map, int nb_bits, int nb_input_bits, int nb_registers, int nb_input_registers);
void Cleanup(modbus_t* ctx[], size_t dim);
int InitModbusSlaveNode(modbus_t** mb_context);

#endif /* __SLAVE_REGISTERS_DEF_H */
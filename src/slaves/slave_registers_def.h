#ifndef __SLAVE_REGISTERS_DEF_H
#define __SLAVE_REGISTERS_DEF_H

#include "modbus-rtu.h"
#include "../com.h"


#define INPUT_BITS_MAX          5
#define BITS_MAX                5
#define INPUT_REGISTERS_MAX     5
#define HOLDING_REGISTERS_MAX   5



typedef enum
{
    UNSIGNED = 0,
    SIGNED
} modbus_data_type_t;

typedef struct u16_regs_t
{
    uint16_t reg;
    uint16_t value;
    modbus_data_type_t type;
} u16_regs_t;


typedef struct bool_regs_t
{
    uint16_t reg;
    uint8_t value;
} bool_regs_t;


typedef struct modbus_slave_t
{
    modbus_t* ctx;
    modbus_mapping_t* map;
} modbus_slave_t;



int InitModbusMapping(modbus_mapping_t** map, int nb_bits, int nb_input_bits, int nb_registers, int nb_input_registers);
void Cleanup(modbus_t* ctx[], size_t dim);
int InitModbusSlaveNode(modbus_t** mb_context, const mb_param_t* param);
int SlavePollReceive(modbus_t* mb_context, uint8_t* req_buf);
void PrintModbusMap(modbus_mapping_t* map);

uint16_t GetBitsArrayLenght();
uint16_t GetInputBitsArrayLenght();
uint16_t GetRegistersArrayLenght();
uint16_t GetInputRegistersArrayLenght();



#endif /* __SLAVE_REGISTERS_DEF_H */
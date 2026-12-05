// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Jacopo Serafin
#include <stdint.h>
#include <stdio.h>
#include <errno.h>
#include "modbus-rtu.h"
#include "../com.h"
#include "slave_registers_def.h"



/*
    Discrete Inputs (RO) - 1bit - "input_bits"
    Coils (RW) - 1bit - "bits"
    Input Registers (RO) - 16bit - "input_registers"
    Holding Registers (RW) - 16bit - "registers"
*/

// Addresses MUST be progressive!
// Addresses MUST start from 0!
// Func 03, 04, 06
u16_regs_t my_holding_registers[] =
{   
    // Reg, default
    {0x0000, 0x0010, UNSIGNED},
    {0x0001, 0x0034, UNSIGNED},
    {0x0002, 0x00AB, UNSIGNED},
};

u16_regs_t my_input_registers[] =
{   
    // Reg, default
    {0x0000, 0x0010, UNSIGNED},
    {0x0001, 0x0034, UNSIGNED},
    {0x0002, 0x00AB, UNSIGNED},
};

// Func 01, 02, 05
bool_regs_t my_bits_registers[] =
{
    {0x0000, 0x01},
    {0x0001, 0x01},
    {0x0002, 0x00}
};

bool_regs_t my_input_bits_registers[] =
{
    {0x0000, 0x01},
    {0x0001, 0x01},
    {0x0002, 0x00}
};



// Caller should handle the error correctly (eg. freeing the ctx)
// Input number of register should be consistent with initialized array!
int InitModbusMapping(modbus_mapping_t** map, int nb_bits, int nb_input_bits, int nb_registers, int nb_input_registers)
{
    if(*map != NULL)
    {
        fprintf(stderr, "Mapping already exists!");
        return -1;
    }

    if(nb_bits > BITS_MAX || nb_input_bits > INPUT_BITS_MAX ||
        nb_registers > HOLDING_REGISTERS_MAX || nb_input_registers > INPUT_REGISTERS_MAX)
    {
        fprintf(stderr, "Requested registers exceeds maximum dimension!!");
        return -1;
    }

    *map = modbus_mapping_new(nb_bits, nb_input_bits, nb_registers, nb_input_registers);
    if (*map == NULL) 
    {
        fprintf(stderr, "Failed to allocate the mapping: %s\n", modbus_strerror(errno));
        return -1;
    }
    

    // Set defined values into lib struct
    for(uint16_t i=0; i<nb_bits; i++)
    {
        (*map)->tab_bits[i] = my_bits_registers[i].value;
    }

    for(uint16_t i=0; i<nb_input_bits; i++)
    {
        (*map)->tab_input_bits[i] = my_input_bits_registers[i].value;
    }

    for(uint16_t i=0; i<nb_input_registers; i++)
    {
        (*map)->tab_input_registers[i] = my_input_registers[i].value;
    }

    for(uint16_t i=0; i<nb_registers; i++)
    {
        (*map)->tab_registers[i] = my_holding_registers[i].value;
    }

#if defined(DEBUG)
    PrintModbusMap(*map);
#endif

    return 0;
}


// Everyone listens to same port.
// Messages will be managed by slave address.
// Caller is responsible to clear memory
int InitModbusSlaveNode(modbus_t** mb_context, const mb_param_t* param)
{
    if(*mb_context != NULL)
    {
        fprintf(stderr, "Modbus context already initialized!\n");
        return -1;
    }
        
    *mb_context = modbus_new_rtu(param->device_port, 
                                    param->baudrate, 
                                    param->parity, 
                                    param->data_bit, 
                                    param->stop_bit);
    if(*mb_context ==  NULL)
    {
        fprintf(stderr, "Modbus slave context creation failed: %s\n", 
                modbus_strerror(errno));
        
        return -1;
    }

    // 1sec timeout for simple non-blocking
    if(modbus_set_indication_timeout(*mb_context, 2, 0) != 0)
    {
        fprintf(stderr, "Modbus slave set timeout failed: %s\n", 
                modbus_strerror(errno));
    
        return -1;
    }

    if(modbus_connect(*mb_context) != 0)
    {
        fprintf(stderr, "Connection to bus failed: %s\n", modbus_strerror(errno));
        return -1;
    }

    return 0;
}


int SlavePollReceive(modbus_t* mb_context, uint8_t* req_buf)
{
    int ret = -1;

    // Poll for request (if timeout, it's ok)
    ret = modbus_receive(mb_context, req_buf);
    // if(errno == ETIMEDOUT)  // Wanted behaviour
    //     return 0;

    if(ret == -1 && errno != ETIMEDOUT)
    {
        fprintf(stderr, "%s\n", modbus_strerror(errno));
    }
    else if(ret == 0)
    {
        printf("Request received but lenght is zero, %s\n", modbus_strerror(errno));
    }

    return ret;
}




void PrintModbusMap(modbus_mapping_t* map)
{
    if(map == NULL)
    {
        return;
    }

    for(uint16_t i=0; i<map->nb_bits; i++)
    {
        printf("Bit[%04X]: %-d\n", i, map->tab_bits[i]);
    }

    for(uint16_t i=0; i<map->nb_input_bits; i++)
    {
        printf("InputBit[%04X]: %-d\n", i, map->tab_input_bits[i]);
    }

    for(uint16_t i=0; i<map->nb_input_registers; i++)
    {
        printf("InputRegister[%04X]: %-d\n", i, map->tab_input_registers[i]);
    }

    for(uint16_t i=0; i<map->nb_registers; i++)
    {
        printf("Register[%04X]: %-d\n", i, map->tab_registers[i]);
    }
}


// TODO: More control on data
uint16_t GetBitsArrayLenght()
{
    uint16_t ret = 0;

    ret = sizeof(my_bits_registers) / sizeof(bool_regs_t);

    return ret;
}

uint16_t GetInputBitsArrayLenght()
{
    uint16_t ret = 0;

    ret = sizeof(my_input_bits_registers) / sizeof(bool_regs_t);

    return ret;
}

uint16_t GetRegistersArrayLenght()
{
    uint16_t ret = 0;

    ret = sizeof(my_holding_registers) / sizeof(u16_regs_t);

    return ret;
}

uint16_t GetInputRegistersArrayLenght()
{
    uint16_t ret = 0;

    ret = sizeof(my_input_registers) / sizeof(u16_regs_t);

    return ret;
}


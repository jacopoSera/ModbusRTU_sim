// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Jacopo Serafin
#include <stdint.h>
#include <stdio.h>
#include <errno.h>
#include "modbus-rtu.h"
#include "../com.h"
#include "slave_registers_def.h"
#include "../log.h"


/*
    Discrete Inputs (RO) - 1bit - "input_bits"
    Coils (RW) - 1bit - "bits"
    Input Registers (RO) - 16bit - "input_registers"
    Holding Registers (RW) - 16bit - "registers"
*/




// TODO: libmodbus first address is 0. Ok?
// Caller should handle the error correctly (eg. freeing the ctx)
// Input number of register should be consistent with initialized array!
int InitModbusMapping(modbus_mapping_t** map, const mb_map_info_t* mb_info)
{
    if(*map != NULL)
    {
        LOG_ERR("Mapping already exists!");
        return -1;
    }

    if(mb_info->coil_count > BITS_MAX || mb_info->discrete_input_count > INPUT_BITS_MAX ||
        mb_info->holding_count > HOLDING_REGISTERS_MAX || mb_info->input_count > INPUT_REGISTERS_MAX)
    {
        LOG_ERR("Requested registers exceeds maximum dimension!!");
        return -1;
    }

    *map = modbus_mapping_new(mb_info->coil_count, mb_info->discrete_input_count, 
                                mb_info->holding_count, mb_info->input_count);
    if (*map == NULL) 
    {
        LOG_ERR("Failed to allocate the mapping: %s", modbus_strerror(errno));
        return -1;
    }
    
    // Load default values from .yml config
    for(uint16_t i=0; i<mb_info->coil_count; i++)
    {
        (*map)->tab_bits[i] = mb_info->coil[i].value;
    }

    for(uint16_t i=0; i<mb_info->discrete_input_count; i++)
    {
        (*map)->tab_input_bits[i] = mb_info->discrete_input[i].value;
    }

    for(uint16_t i=0; i<mb_info->holding_count; i++)
    {
        (*map)->tab_registers[i] = mb_info->holding[i].value;
    }

    for(uint16_t i=0; i<mb_info->input_count; i++)
    {
        (*map)->tab_input_registers[i] = mb_info->input[i].value;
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
        LOG_ERR("Modbus context already initialized!");
        return -1;
    }
        
    *mb_context = modbus_new_rtu(param->device_port, 
                                    param->baudrate, 
                                    param->parity, 
                                    param->data_bit, 
                                    param->stop_bit);
    if(*mb_context ==  NULL)
    {
        LOG_ERR("Modbus slave context creation failed: %s", 
                modbus_strerror(errno));
        
        return -1;
    }

    // 1sec timeout for simple non-blocking
    if(modbus_set_indication_timeout(*mb_context, 2, 0) != 0)
    {
        LOG_ERR("Modbus slave set timeout failed: %s", 
                modbus_strerror(errno));
    
        return -1;
    }

    if(modbus_connect(*mb_context) != 0)
    {
        LOG_ERR("Connection to bus failed: %s", modbus_strerror(errno));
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
        LOG_ERR("%s", modbus_strerror(errno));
    }
    else if(ret == 0)
    {
        LOG_INFO("Request received but lenght is zero, %s", modbus_strerror(errno));
    }

    return ret;
}




void PrintModbusMap(modbus_mapping_t* map)
{
#if defined(DEBUG)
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
        printf("InputRegister[%04X]: %-4.4X\n", i, map->tab_input_registers[i]);
    }

    for(uint16_t i=0; i<map->nb_registers; i++)
    {
        printf("Register[%04X]: %-4.4X\n", i, map->tab_registers[i]);
    }
#else
    UNUSED(map);
#endif
}


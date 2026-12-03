// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Jacopo Serafin
#include <stdint.h>
#include <stdio.h>
#include <errno.h>
#include "modbus-rtu.h"




// TODO: Devo creare una struttura dove tenere le info 

/*
    Discrete Inputs (RO) - 1bit - "input_bits"
    Coils (RW) - 1bit - "bits"
    Input Registers (RO) - 16bit - "input_registers"
    Holding Registers (RW) - 16bit - "registers"
*/

// typedef struct slave_registers_def
// {
//     uint8_t input_bits[INPUT_BITS_MAX];                 // 1-bit value
//     uint8_t bits[BITS_MAX];                             // 1-bit value
//     uint16_t input_registers[INPUT_REGISTERS_MAX];      // 16-bit value
//     uint16_t holding_registers[HOLDING_REGISTERS_MAX];  // 16-bit value
// } slave_registers_def;

// slave_registers_def slave_0_registers = {
//     .input_bits = {},
// };

    // modbus_mapping_t* slave_0_map = modbus_mapping_new(0, 0, 10, 0);
    // if (slave_0_map == NULL) {
    //     fprintf(
    //         stderr, "Failed to allocate the mapping: %s\n",
    //         modbus_strerror(errno)
    //     );
    //     //modbus_free(ctx);
    //     Cleanup(slave_context, SLAVE_NUM);
    //     return -1;
    // }


typedef struct modbus_slave_t
{
    modbus_t* ctx;
    modbus_mapping_t* map;
} modbus_slave_t;


// Caller should handle the error correctly (eg. freeing the ctx)
int InitModbusMapping(modbus_mapping_t** map, int nb_bits, int nb_input_bits, int nb_registers, int nb_input_registers)
{
    if(*map != NULL)
    {
        fprintf(stderr, "Mapping already exists!");
        return -1;
    }

    *map = modbus_mapping_new(nb_bits, nb_input_bits, nb_registers, nb_input_registers);
    if (*map == NULL) 
    {
        fprintf(stderr, "Failed to allocate the mapping: %s\n", modbus_strerror(errno));
        return -1;
    }
    
    printf("Mapped %u holding registers\n", (*map)->nb_registers);
    printf("Mapped %u input registers\n", (*map)->nb_input_registers);
    printf("Mapped %u bits\n", (*map)->nb_bits);
    printf("Mapped %u input bits\n", (*map)->nb_input_bits);

    return 0;
}


// Everyone listens to same port.
// Messages will be managed by slave address.
int InitModbusSlaveNode(modbus_t** mb_context)
{
    int baudrate = 9600;
    char parity = 'N';
    int data_bit = 8;
    int stop_bit = 1;
    const char* device = "/dev/pts/7";

    if(*mb_context != NULL)
    {
        fprintf(stderr, "Modbus context already initialized!\n");
        return -1;
    }
        
    *mb_context = modbus_new_rtu(device, baudrate, parity, data_bit, stop_bit);
    if(*mb_context ==  NULL)
    {
        fprintf(stderr, "Modbus master context creation failed: %s\n", 
                modbus_strerror(errno));
        
        return -1;
    }

    if(modbus_connect(*mb_context) != 0)
    {
        fprintf(stderr, "Connection to modbus master failed: %s\n", modbus_strerror(errno));
        modbus_free(*mb_context);
        return -1;
    }

    return 0;
}


void Cleanup(modbus_t* ctx[], size_t dim)
{
    for(size_t i=0; i<dim; i++)
    {
        modbus_free(ctx[i]);
    }
}




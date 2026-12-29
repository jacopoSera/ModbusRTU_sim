// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Jacopo Serafin

#include "modbus/modbus-rtu.h"
#include "../com.h"
#include <stdio.h>
#include <errno.h>



#define REG_READ_MAX 64 /**< Reply array size */



static modbus_t* mb_master_context = NULL;
static mb_param_t param = {
    .baudrate = 9600,
    .parity = 'N',
    .data_bit = 8,
    .stop_bit = 1,
    .device_port = "/dev/pts/9"
};

// Index is requested register (addr_base + nb)
static uint16_t tab_reg[REG_READ_MAX] = {0};





int master_read_holding(int slave_addr, int reg)
{
    if(reg == 0)
        return -1;

    if(modbus_set_slave(mb_master_context, slave_addr) != 0)
    {
        fprintf(stderr, "Set slave failed: %s\n", modbus_strerror(errno));
        return -1;
    }
    
    modbus_set_debug(mb_master_context, 1);
    
    // Non si imposta di nuovo l'indirizzo della slave perchè già settato!!
    int rc = modbus_read_registers(mb_master_context, reg, 1, &tab_reg[0]);
    if (rc == -1) 
    {
        fprintf(stderr, "Read holding register failed: %s\n", modbus_strerror(errno));
        return -1;
    }

    printf("Slave: %u - register: %02X - data: %04X\n", slave_addr, reg, tab_reg[reg-1]);

    return 0;
}




int InitModbusMasterNode(void)
{
    if(mb_master_context != NULL)
    {
        fprintf(stderr, "Modbus context already initialized!\n");
        return -1;
    }
        
    mb_master_context = modbus_new_rtu(param.device_port, param.baudrate, param.parity, param.data_bit, param.stop_bit);
    if(mb_master_context ==  NULL)
    {
        fprintf(stderr, "Modbus master context creation failed: %s\n", 
                modbus_strerror(errno));
        
        return -1;
    }

    if(modbus_connect(mb_master_context) != 0)
    {
        fprintf(stderr, "Connection to modbus master failed: %s\n", modbus_strerror(errno));
        modbus_free(mb_master_context);
        return -1;
    }

    return 0;
}


void Cleanup(void)
{
    modbus_free(mb_master_context);
}
// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Jacopo Serafin
#define _DEFAULT_SOURCE

#include <stdio.h>
#include <errno.h>
#include <unistd.h>
#include "modbus/modbus-rtu.h"


#define SLAVE_NUM   4


static void Cleanup(modbus_t* ctx[], size_t dim);
static int InitModbusSlaveNode(modbus_t** mb_context);



int main(void)
{
    modbus_t* slave_context[SLAVE_NUM] = {0};

    for(uint8_t i=0; i<SLAVE_NUM; i++)
    {
        int ret = InitModbusSlaveNode(&slave_context[i]);
        if(ret != 0)
        {
            fprintf(stderr, "Failed to initialized Modbus context for slave %d : %s\n", 
                            i, modbus_strerror(errno));

            Cleanup(slave_context, SLAVE_NUM);
            return -1;
        }

        ret = modbus_set_slave(slave_context[i], 10+i);
        if(ret != 0)
        {
            fprintf(stderr, "Failed to set address for slave %d : %s\n", 
                            i, modbus_strerror(errno));
            
            Cleanup(slave_context, SLAVE_NUM);
            return -1;
        }

        printf("Slave %d (address: %d) correctly initialized\n", i, 10+i);
    }

    while(1)
    {
        // Poll for request

        // Compute a value
        sleep(1);
        // Reply
    }

    Cleanup(slave_context, SLAVE_NUM);

    return 0;
}


// Everyone listens to same port.
// Messages will be managed by slave address.
static int InitModbusSlaveNode(modbus_t** mb_context)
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


static void Cleanup(modbus_t* ctx[], size_t dim)
{
    for(size_t i=0; i<dim; i++)
    {
        modbus_free(ctx[i]);
    }
}
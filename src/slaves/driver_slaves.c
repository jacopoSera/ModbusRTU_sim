// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Jacopo Serafin
#define _DEFAULT_SOURCE

#include <stdio.h>
#include <errno.h>
#include <unistd.h>
#include <signal.h>
#include <stdbool.h>
#include <stdlib.h>
#include "modbus/modbus-rtu.h"
#include "slave_registers_def.h"

#define SLAVE_NUM   1 //4




void sigint_handler(int signal);




bool clean_exit_flag = false;
modbus_t* slave_context[SLAVE_NUM] = {0};
modbus_mapping_t* slave_map = {0};


int main(void)
{
    int ret = -1;

    // Process Setup
    struct sigaction act = {0};

    act.sa_handler = &sigint_handler;

    sigaction(SIGINT, &act, NULL);
    // --------------------------------------- //

    for(uint8_t i=0; i<SLAVE_NUM; i++)
    {
        ret = InitModbusSlaveNode(&slave_context[i]);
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

    ret = InitModbusMapping(&slave_map, BITS_MAX, INPUT_BITS_MAX, HOLDING_REGISTERS_MAX, INPUT_REGISTERS_MAX);
    if(ret != 0)
    {
        modbus_free(slave_context[0]);
        modbus_mapping_free(slave_map);

        return -1;
    }

    printf("Mapping for slave 0 correctly initialized\n\n");

    uint8_t req[MODBUS_MAX_ADU_LENGTH] = {0};
    

    do
    {
        // Poll for request
        ret = modbus_receive(slave_context[0], req);
        if(ret == -1)
        {
            fprintf(stderr, "%s\n", modbus_strerror(errno));
        }
        else if(ret == 0)
        {
            printf("Request received but lenght is zero\n");
        }
        else
        {
            printf("Request received. Lenght is %d\n", ret);
            printf("%02X %02X %02X%02X %02X%02X %02X%02X\n", 
                    req[0], req[1], req[2], req[3], req[4], req[5], req[6], req[7]);
        }

        // Compute a value (assuming read req)
        slave_map->tab_bits[1] = 1;
        slave_map->tab_input_bits[1] = 1;
        slave_map->tab_input_registers[1] = 20;
        slave_map->tab_registers[1] = 30;

        // Reply
        ret = modbus_reply(slave_context[0], req, ret, slave_map);
        if(ret == -1)
        {
            fprintf(stderr, "%s\n", modbus_strerror(errno));
        }
        else
        {
            printf("Response sent. Lenght is %d\n", ret);
        }

    } while(clean_exit_flag == false);  // If loop blocks, cannot exit.

    Cleanup(slave_context, SLAVE_NUM);

    return 0;
}



void sigint_handler(int signal)
{
    if (signal == SIGINT)
    {
        printf("\nIntercepted SIGINT!\n");
        clean_exit_flag = true;
        Cleanup(slave_context, SLAVE_NUM);
        exit(0);
    }  
}
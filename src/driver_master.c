// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Jacopo Serafin
#define _DEFAULT_SOURCE

#include <stdio.h>
#include <stdbool.h>
#include <errno.h>
#include <unistd.h>
#include <time.h>
#include "modbus/modbus-rtu.h"
#include "master_shell.h"


static int InitModbusMasterNode(modbus_t* mb_context);


int main(void)
{
    modbus_t* context = NULL;
    bool exit_cmd = false;

    if(InitShellCommands() != 0)
    {
        fprintf(stderr, "Error initializing the shell\n");
        return -1;
    }


    if(InitModbusMasterNode(context) != 0)
    {
        return -1;
    }

    // Interactive shell
    do
    {
        exit_cmd = ModbusMasterInteractiveShell();
        usleep(10000);    //10ms
    } while (exit_cmd==true);
    

    // Cleanup
    modbus_free(context);

    return 0;
}


static int InitModbusMasterNode(modbus_t* mb_context)
{
    int baudrate = 9600;
    char parity = 'N';
    int data_bit = 8;
    int stop_bit = 1;
    const char* device = "/dev/pts/6";  // Altra end a /dev/pts/7

    if(mb_context != NULL)
    {
        fprintf(stderr, "Modbus context already initialized!\n");
        return -1;
    }
        
    mb_context = modbus_new_rtu(device, baudrate, parity, data_bit, stop_bit);
    if(mb_context ==  NULL)
    {
        fprintf(stderr, "Modbus master context creation failed: %s\n", 
                modbus_strerror(errno));
        
        return -1;
    }

    if(modbus_connect(mb_context) != 0)
    {
        fprintf(stderr, "Connection to modbus master failed: %s\n", modbus_strerror(errno));
        modbus_free(mb_context);
        return -1;
    }

    // if(modbus_set_slave(mb_context, 10) != 0)
    // {
    //     fprintf(stderr, "Set slave failed: %s", modbus_strerror(errno));
    //     modbus_free(mb_context);
    //     return -1;
    // }

    return 0;
}





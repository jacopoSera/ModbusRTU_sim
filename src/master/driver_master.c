// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Jacopo Serafin
#define _DEFAULT_SOURCE

#include <stdio.h>
#include <stdbool.h>
#include <unistd.h>
#include "master_shell.h"
#include "func_master.h"






int main(void)
{
    bool exit_cmd = false;

    if(InitShellCommands() != 0)
    {
        fprintf(stderr, "Error initializing the shell\n");
        return -1;
    }


    if(InitModbusMasterNode() != 0)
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
    Cleanup();

    return 0;
}








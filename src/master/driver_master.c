// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Jacopo Serafin
#define _DEFAULT_SOURCE

#include <stdio.h>
#include <stdbool.h>
#include <unistd.h>
#include <signal.h>
#include <stdlib.h>
#include "master_shell.h"
#include "func_master.h"



void sigint_handler(int signal);


int main(void)
{
    bool exit_cmd = false;


    // Process Setup
    struct sigaction act = {0};

    act.sa_handler = &sigint_handler;

    sigaction(SIGINT, &act, NULL);
    // --------------------------------------- //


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



void sigint_handler(int signal)
{
    if (signal == SIGINT)
    {
        printf("\nIntercepted SIGINT!\n");
        Cleanup();
        exit(0);
    }  
}




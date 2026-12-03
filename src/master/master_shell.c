// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Jacopo Serafin
#include "master_shell.h"
#include "func_master.h"
#include "modbus/modbus-rtu.h"
#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <stdbool.h>

#define NUM_OF_CMDS     4
#define BUF_DIM         32

// Super-simple version
static int shell_read_holding(void);
static int shell_write_holding(void);
static int shell_show_help(void);
static int shell_exit(void);






typedef struct _shell_cmd_t
{
    char cmd_name[8];
    char description[32];
    int (*f_ptr)(void); // No args allowed
} shell_cmd_t;


typedef struct _shell_cmd_manager_t
{
    shell_cmd_t* cmds[NUM_OF_CMDS];
    uint8_t dimension;  // High-watermark of static array
} shell_cmd_manager_t;


shell_cmd_manager_t shell_manager = {0};


// -------------------- commands list ----------------------- //
shell_cmd_t r_hold = {
    .cmd_name = "r_hold",
    .description = "Read one holding register",
    .f_ptr = shell_read_holding
};

shell_cmd_t w_hold = {
    .cmd_name = "w_hold",
    .description = "Write one holding register",
    .f_ptr = shell_write_holding
};

shell_cmd_t help = {
    .cmd_name = "help",
    .description = "show cmds",
    .f_ptr = shell_show_help
};

shell_cmd_t exit_cmd = {
    .cmd_name = "exit",
    .description = "close program",
    .f_ptr = shell_exit
};
// ------------------------------------------------------------------------- //




// Arguments not supported
int ModbusMasterInteractiveShell(void)
{
    char in_buffer_cmd[BUF_DIM] = {0};
    bool found = false;
    int retval = -1;

    printf("> ");

    // Wait for input
    if(fgets(in_buffer_cmd, sizeof(in_buffer_cmd), stdin) != NULL)
    {
        in_buffer_cmd[strcspn(in_buffer_cmd, "\r\n")] = '\0';

        for(uint8_t i=0; i<shell_manager.dimension; i++)
        {
            if(strcmp(in_buffer_cmd, shell_manager.cmds[i]->cmd_name) == 0)
            {
                found = true;
                // Execute command
                shell_manager.cmds[i]->f_ptr();

                if(strcmp("exit", shell_manager.cmds[i]->cmd_name) == 0)
                    retval = 0;
                
                break;
            }
        }

        if(found == false)
            printf("Command not found!\n"); 
    }

    return retval;
}







static int shell_show_help(void)
{
    printf("\n%-20s %-s\n", "COMMAND", "DESCRIPTION");

    for(uint8_t i=0; i<shell_manager.dimension; i++)
    {
        printf("%-20s %-s\n", shell_manager.cmds[i]->cmd_name, 
                            shell_manager.cmds[i]->description);
    }

    return 0;
}


static int shell_read_holding(void)
{
    int ret = master_read_holding(10, 1);
    if(ret != 0)
    {
        fprintf(stderr, "master_read_holding failed\n");
        return -1;
    }

    return 0;
}

static int shell_write_holding(void)
{
    printf("TODO\n");
    return 0;
}


static int shell_exit(void)
{
    return 0;
}





// TODO: Set errno?
// TODO: More input check
int ShellRegisterCommand(shell_cmd_t* cmd)
{
    int retval = -1;

    if(shell_manager.dimension < NUM_OF_CMDS && cmd != NULL)
    {
        shell_manager.cmds[shell_manager.dimension] = cmd;
        shell_manager.dimension++;
        retval = 0;
    }
    else
    {
        retval = -1;
    }

    return retval;
}


int InitShellCommands(void)
{
    int ret = -1;

    ret = ShellRegisterCommand(&help);
    if(ret != 0)
        return -1;

    ret = ShellRegisterCommand(&r_hold);
    if(ret != 0)
        return -1;

    ret = ShellRegisterCommand(&w_hold);
    if(ret != 0)
        return -1;
    
    ret = ShellRegisterCommand(&exit_cmd);
    if(ret != 0)
        return -1;
    
    return 0;
}

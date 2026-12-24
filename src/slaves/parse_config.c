// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Jacopo Serafin

// Only holding registers supported for now
#include <stdio.h> 
#include <unistd.h> 
#include <stdint.h>
#include <dirent.h>

/**
 * path_buf is valid only when return value is 0
 */
int ParseArgs(int argc, char* argv[], char path_buf[], uint16_t buf_size)
{
    int retval = -1;
    int opt = 0;
    char* usage_str = "usage: -p <path_to_config_yamls>";

    while( (opt = getopt(argc, argv, ":p:h")) != -1)
    {
        switch(opt)
        {
            case 'h':   // help
                printf("Modbus RTU slave simulator over USB. %s", usage_str);
                retval = -1;
                break;

            case 'p':
                // String path is expected
                printf("%s\n", optarg);
                snprintf(path_buf, buf_size, optarg);
                retval = 0;
                break;

            case ':':
                fprintf(stderr, "Argument missing. %s\n", usage_str);
                retval = -1;
                break;

            case '?':
            default:
                fprintf(stderr, "Unknown argument. %s\n", usage_str);
                retval = -1;
                break;
        }
    }

    // Check for correctness
    if(optind <= 1)
    {
        fprintf(stderr, "No argument provided. %s\n", usage_str);
        retval = -1;
    }

    return retval;
}



/**
 * Look-up every .yml files in path[] and
 * parses them.
 */
int ParseConfigFiles(char path[], uint8_t max_devices)
{
    int retval = -1;



    return retval;
}


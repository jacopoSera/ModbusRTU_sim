// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Jacopo Serafin

// Only holding registers supported for now
#include <stdio.h> 
#include <unistd.h> 
#include <string.h>
#include <stdint.h>
#include <dirent.h>
#include <stdbool.h>
#include "slave_registers_def.h"
#include "../../libcyaml/include/cyaml/cyaml.h" // FIXME: Horror.
#include "../com.h"
#include "parse_config.h"
#include "../log.h"
#include "../version.h"


#define SER_CONF_FILE_NAME_STR  "serial_conf.yml"   // Fixed. Only one.
#define DEV_PREFIX_FILE_NAME_STR "dev_"             // Whatever after


/* Create our CYAML configuration. */
static const cyaml_config_t config = {
	.log_fn = cyaml_log,            /* Use the default logging function. */
	.mem_fn = cyaml_mem,            /* Use the default memory allocator. */
	.log_level = CYAML_LOG_WARNING, /* Logging errors and warnings only. */
};


static const cyaml_strval_t parity_strings[] = {
    { "N", MB_PARITY_NONE },
    { "E", MB_PARITY_EVEN },
    { "O", MB_PARITY_ODD  },
};

static const cyaml_strval_t type_strings[] = {
    {"U16", UNSIGNED},
    {"I16", SIGNED},
    {"BOOL", BOOL},
};


static const cyaml_schema_field_t device_field_schema[] = {
    CYAML_FIELD_UINT("address", CYAML_FLAG_DEFAULT,
        struct mb_map_info_t, dev_addr),
    CYAML_FIELD_STRING("name", CYAML_FLAG_DEFAULT,
        struct mb_map_info_t, name, 1),
    CYAML_FIELD_END       
};

// For U16 data
static const cyaml_schema_field_t register_field_schema[] = {
    CYAML_FIELD_STRING("name", CYAML_FLAG_DEFAULT,
        struct mb_reg_info_t, name, 1),
    CYAML_FIELD_UINT("addr", CYAML_FLAG_DEFAULT,
        struct mb_reg_info_t, addr),
    CYAML_FIELD_ENUM("type", CYAML_FLAG_STRICT,   // Only defined strings
        struct mb_reg_info_t, type, type_strings, CYAML_ARRAY_LEN(type_strings)),
    CYAML_FIELD_FLOAT("scale", CYAML_FLAG_DEFAULT,
        struct mb_reg_info_t, scale),
    CYAML_FIELD_UINT("value", CYAML_FLAG_DEFAULT,
        struct mb_reg_info_t, value),
    CYAML_FIELD_END
};

// For BOOL data
static const cyaml_schema_field_t bit_field_schema[] = {
    CYAML_FIELD_STRING("name", CYAML_FLAG_DEFAULT,
        struct mb_bit_info_t, name, 1),
    CYAML_FIELD_UINT("addr", CYAML_FLAG_DEFAULT,
        struct mb_bit_info_t, addr),
    CYAML_FIELD_ENUM("type", CYAML_FLAG_STRICT,   // Only defined strings
        struct mb_bit_info_t, type, type_strings, CYAML_ARRAY_LEN(type_strings)),
    CYAML_FIELD_FLOAT("scale", CYAML_FLAG_DEFAULT,
        struct mb_bit_info_t, scale),
    CYAML_FIELD_BOOL("value", CYAML_FLAG_DEFAULT,
        struct mb_bit_info_t, value),
    CYAML_FIELD_END
};


static const cyaml_schema_value_t register_schema = {
    CYAML_VALUE_MAPPING(CYAML_FLAG_DEFAULT, struct mb_reg_info_t,
        register_field_schema),
};


static const cyaml_schema_value_t bit_schema = {
    CYAML_VALUE_MAPPING(CYAML_FLAG_DEFAULT, struct mb_bit_info_t,
        bit_field_schema),
};


static const cyaml_schema_field_t mb_dev_fields_schema[] = {
    CYAML_FIELD_MAPPING("device", CYAML_FLAG_DEFAULT,
        struct mb_map_info_t, name, device_field_schema),
    
    CYAML_FIELD_SEQUENCE("coils", CYAML_FLAG_DEFAULT, 
        struct mb_map_info_t, coil, 
        &bit_schema, 0, CYAML_UNLIMITED),
    
    CYAML_FIELD_SEQUENCE("discrete_inputs", CYAML_FLAG_DEFAULT, 
        struct mb_map_info_t, discrete_input, 
        &bit_schema, 0, CYAML_UNLIMITED),
    
    CYAML_FIELD_SEQUENCE("holding", CYAML_FLAG_DEFAULT, 
        struct mb_map_info_t, holding, 
        &register_schema, 0, CYAML_UNLIMITED),

    CYAML_FIELD_SEQUENCE("input", CYAML_FLAG_DEFAULT, 
        struct mb_map_info_t, input, 
        &register_schema, 0, CYAML_UNLIMITED),
    CYAML_FIELD_END
};


static const cyaml_schema_field_t serial_fields_schema[] = {
    CYAML_FIELD_UINT("baud", CYAML_FLAG_DEFAULT,
        struct mb_param_t, baudrate),
    CYAML_FIELD_ENUM("parity", CYAML_FLAG_STRICT,   // Only defined strings
        struct mb_param_t, parity, parity_strings, CYAML_ARRAY_LEN(parity_strings)),
    CYAML_FIELD_UINT("data_bit", CYAML_FLAG_DEFAULT,
        struct mb_param_t, data_bit),
    CYAML_FIELD_UINT("stop_bit", CYAML_FLAG_DEFAULT,
        struct mb_param_t, stop_bit),
    CYAML_FIELD_STRING("port", CYAML_FLAG_DEFAULT,
        struct mb_param_t, device_port, 1),
    CYAML_FIELD_END
};


// Register .yml files
static const cyaml_schema_value_t mb_dev_schema = {
    CYAML_VALUE_MAPPING(CYAML_FLAG_POINTER,
    struct mb_map_info_t, mb_dev_fields_schema),
};


// Serial config .yml file
static const cyaml_schema_value_t serial_schema = {
    CYAML_VALUE_MAPPING(CYAML_FLAG_POINTER,
    struct mb_param_t, serial_fields_schema),
};



static int ParseYmlConfigFile(char file_path[], mb_map_info_t** dev_info);
static void PrintMbRegInfo(const mb_reg_info_t* reg, uint16_t dim);
static void PrintMbBitInfo(const mb_bit_info_t* reg, uint16_t dim);





/**
 * path_buf is valid only when return value is 0
 */
int ParseArgs(int argc, char* argv[], char path_buf[], uint16_t buf_size)
{
    int retval = -1;
    int opt = 0;
    char* usage_str = "usage: -p <path_to_config_yamls>";

    // TODO: Make it more robust. (eg. --help)
    while( (opt = getopt(argc, argv, ":p:h")) != -1)
    {
        switch(opt)
        {
            case 'h':   // help
                printf("Modbus RTU slave simulator over USB. Version: %d.%d.%d\n", 
                    MAJOR, MINOR, BUILD);
                printf("%s\n", usage_str);
                retval = -1;
                break;

            case 'p':
                // String path is expected
                //printf("%s\n", optarg);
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
 * Look-up every dev_<>.yml files in path[] and
 * parses them.
 */
int ParseConfigFiles(char base_path[], uint8_t max_devices, mb_map_info_t** dev_info)
{
    int retval = -1;
    uint8_t file_cnt = 0;
    bool error = false;

    struct dirent *de;  // Pointer for directory entry
 
    if(base_path == NULL || strlen(base_path) == 0 || strlen(base_path) > PATH_MAX_DIM || *dev_info != NULL)
    {
        LOG_ERR("ParseConfigFiles: Invalid arguments");
        return -1;
    }


    DIR *dr = opendir(base_path);

    if (dr == NULL)
    {
        LOG_ERR("Could not open current directory");
        return -1;
    }

    while ((de = readdir(dr)) != NULL)
    {
        const char *ext = strrchr(de->d_name, '.');

        /**
         * - Must be a .yml file
         * - Must start with "dev_" prefix
         */
        if (ext != NULL && strcmp(ext, ".yml") == 0 &&
            strncmp(de->d_name, DEV_PREFIX_FILE_NAME_STR, 
                    strlen(DEV_PREFIX_FILE_NAME_STR)) == 0)
        {
            file_cnt++;

            if(file_cnt <= max_devices)
            {
                // Compose full path
                char full_path[PATH_MAX_DIM*2] = {0};
                strncpy(full_path, base_path, PATH_MAX_DIM);

                if(strlen(de->d_name) >= PATH_MAX_DIM)
                {
                    error = true;
                    break;
                }
                strcat(full_path, de->d_name);
                //printf("%s\n", full_path);

                int ret = ParseYmlConfigFile(full_path, dev_info);
                if(ret != 0)
                {
                    error = true;
                    break;
                }
                PrintMbMapInfo(*dev_info);
                dev_info++;
            }
            else
            {
                LOG_INFO("Max number (%d) of devices reached", max_devices);
                break;
            }
        }       
    }
    
    if(file_cnt <= 0 || error == true)
        retval = -1;
    else
        retval = 0;

    
    closedir(dr);

    return retval;
}


/**
 * Parses one .yml file into the c struct
 */
static int ParseYmlConfigFile(char file_path[], mb_map_info_t** dev_info)
{
    int retval = 0;
    cyaml_err_t err;
    mb_map_info_t* temp_dev_info = NULL;

    if(file_path == NULL)
    {
        LOG_ERR("ParseYmlConfigFile: Invalid argument(s)");
        return -1;
    }
        
    
    err = cyaml_load_file(file_path, &config,
        &mb_dev_schema, (void **) &temp_dev_info, NULL);

	if (err != CYAML_OK) 
    {
		LOG_ERR("ERROR: %s", cyaml_strerror(err));
		return -1;
	}

    // PrintMbMapInfo(temp_dev_info);
    *dev_info = temp_dev_info;

    //cyaml_free(&config, &mb_dev_schema, temp_dev_info, 0);

    return retval;
}


/**
 * Parses serial config .yml file
 */
int ParseSerialConfigFile(char base_path[], mb_param_t** ser_param)
{
    bool found = false;
    cyaml_err_t err;
    struct dirent *de;  // Pointer for directory entry
    mb_param_t* temp_ptr = NULL;
 
    if(base_path == NULL || strlen(base_path) == 0 || 
        strlen(base_path) > PATH_MAX_DIM || *ser_param != NULL)
    {
        LOG_ERR("ParseSerialConfigFile: Invalid arguments");
        return -1;
    }


    DIR *dr = opendir(base_path);

    if (dr == NULL)
    {
        LOG_ERR("ParseSerialConfigFile: Could not open current directory");
        return -1;
    }

    while ((de = readdir(dr)) != NULL)
    {
        if(strcmp(de->d_name, SER_CONF_FILE_NAME_STR) == 0)
        {
            // Compose full path
            char full_path[PATH_MAX_DIM*2] = {0};
            strncpy(full_path, base_path, PATH_MAX_DIM);

            if(strlen(de->d_name) >= PATH_MAX_DIM)
            {
                LOG_ERR("File name too long!");
                return -1;
            }
            strcat(full_path, de->d_name);

            // Parse
            err = cyaml_load_file(full_path, &config,
                    &serial_schema, (void **) &temp_ptr, NULL);
            
            if (err != CYAML_OK) 
            {
                LOG_ERR("ERROR: %s", cyaml_strerror(err));
                return -1;
            }

            *ser_param = temp_ptr;
            found = true;
            PrintSerialParam(*ser_param);
            break;
        }   
    }

    if(!found)
    {
        LOG_ERR("ParseSerialConfigFile: %s not found", 
                SER_CONF_FILE_NAME_STR);
        return -1;
    }
        
    return 0;
}




void PrintMbMapInfo(const mb_map_info_t* dev_info)
{
#if defined(DEBUG)
    printf("\n");
    printf("name: %s\n", dev_info->name);
    printf("dev_addr: %d\n", dev_info->dev_addr);
    
    printf("\ncoil_count: %d\n", dev_info->coil_count);
    PrintMbBitInfo(&dev_info->coil[0], dev_info->coil_count);

    printf("\ndisc_input_count: %d\n", dev_info->discrete_input_count);
    PrintMbBitInfo(&dev_info->discrete_input[0], dev_info->discrete_input_count);

    printf("\nholding_count: %d\n", dev_info->holding_count);
    PrintMbRegInfo(&dev_info->holding[0], dev_info->holding_count);
    

    printf("\ninput_count: %d\n", dev_info->input_count);
    PrintMbRegInfo(&dev_info->input[0], dev_info->input_count);

    printf("\n");
#else
    UNUSED(dev_info);
#endif
}


static void PrintMbRegInfo(const mb_reg_info_t* reg, uint16_t dim)
{
#if defined(DEBUG)
    printf("| %-10s | %-10s | %-10s | %-10s | %-10s |\n", 
        "Name", "Address", "Value", "Type", "Scale");
    printf("------------------------------------------------------------------\n");
    
    for(uint16_t i=0; i<dim; i++)
    {
        printf("| %-10s | %-10.4X | %-10.4X | %-10d | %-10.1f |\n", 
            reg->name, reg->addr, reg->value, reg->type, reg->scale);
        
        reg++;
    }
#else
    UNUSED(reg);
    UNUSED(dim);
#endif
}


static void PrintMbBitInfo(const mb_bit_info_t* bit, uint16_t dim)
{
#if defined(DEBUG)
    printf("| %-10s | %-10s | %-10s | %-10s | %-10s |\n", 
        "Name", "Address", "Value", "Type", "Scale");
    printf("------------------------------------------------------------------\n");
    
    for(uint16_t i=0; i<dim; i++)
    {
        printf("| %-10s | %-10.4X | %-10d | %-10d | %-10.1f |\n", 
            bit->name, bit->addr, bit->value, bit->type, bit->scale);
        
        bit++;
    }
#else
    UNUSED(bit);
    UNUSED(dim);
#endif
}


void PrintSerialParam(const mb_param_t* param)
{
#if defined(DEBUG)
    printf("\nSerial Parameters:\n");
    printf("port: %s\n", param->device_port);
    printf("baud: %d\n", param->baudrate);
    printf("parity: %c\n", param->parity);
    printf("data_bit: %d\n", param->data_bit);
    printf("stop_bit: %d\n", param->stop_bit);
#else
    UNUSED(param);
#endif
}
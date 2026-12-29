#ifndef __SLAVE_REGISTERS_DEF_H
#define __SLAVE_REGISTERS_DEF_H

#include <stdbool.h>
#include "modbus-rtu.h"
#include "../com.h"


#define INPUT_BITS_MAX          5
#define BITS_MAX                5
#define INPUT_REGISTERS_MAX     5
#define HOLDING_REGISTERS_MAX   5



typedef enum
{
    UNSIGNED = 0,
    SIGNED
} modbus_data_type_t;


typedef struct modbus_slave_t
{
    modbus_t* ctx;
    modbus_mapping_t* map;
} modbus_slave_t;


typedef struct mb_reg_info_t
{
    char name[16];
    uint16_t addr;
    modbus_data_type_t type;    // FIXME: input is string!!
    float scale;
    uint16_t value;
} mb_reg_info_t;


typedef struct mb_bit_info_t
{
    char name[16];
    uint16_t addr;
    modbus_data_type_t type;
    float scale;
    bool value;
} mb_bit_info_t;


/**
 * @brief Used to store config info and values.
 */
typedef struct mb_map_info_t
{
    char name[16];
    uint8_t dev_addr;                               /**< Address of slave device */
    mb_bit_info_t coil[BITS_MAX];
    uint8_t coil_count;                             // Needed by libcyaml
    mb_bit_info_t discrete_input[INPUT_BITS_MAX];
    uint8_t discrete_input_count;                   // Needed by libcyaml
    mb_reg_info_t holding[HOLDING_REGISTERS_MAX];
    uint8_t holding_count;                          // Needed by libcyaml
    mb_reg_info_t input[INPUT_REGISTERS_MAX];
    uint8_t input_count;                            // Needed by libcyaml
} mb_map_info_t;






int InitModbusMapping(modbus_mapping_t** map, const mb_map_info_t* mb_info);
void Cleanup(modbus_t* ctx[], size_t dim);
int InitModbusSlaveNode(modbus_t** mb_context, const mb_param_t* param);
int SlavePollReceive(modbus_t* mb_context, uint8_t* req_buf);
void PrintModbusMap(modbus_mapping_t* map);




#endif /* __SLAVE_REGISTERS_DEF_H */
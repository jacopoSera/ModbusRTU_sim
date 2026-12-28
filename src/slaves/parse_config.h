// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Jacopo Serafin
#ifndef __PARSE_CONFIG_H
#define __PARSE_CONFIG_H

#include "slave_registers_def.h"

int ParseArgs(int argc, char* argv[], char path_buf[], uint16_t buf_size);
int ParseConfigFiles(char path[], uint8_t max_devices, mb_map_info_t** dev_info);
void PrintMbMapInfo(const mb_map_info_t* dev_info);;

#endif /* __PARSE_CONFIG_H */
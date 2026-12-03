// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Jacopo Serafin
#ifndef __FUNC_MASTER_H
#define __FUNC_MASTER_H


int master_read_holding(int slave_addr, int reg);
int InitModbusMasterNode(void);
void Cleanup(void);


#endif /* __FUNC_MASTER_H */
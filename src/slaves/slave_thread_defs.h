#ifndef __SLAVE_THREAD_DEFS_H
#define __SLAVE_THREAD_DEFS_H


#include <pthread.h>
#include "modbus-rtu.h"
#include "slave_registers_def.h"

typedef struct slave_thread_param_t
{
    modbus_t* mb_ctx;
    pthread_mutex_t mtx;
    pthread_cond_t cond_var;    // Only to sleep thread
    bool start_req;
    mb_map_info_t* mb_config;   /**< Ptr to data parsed from .yml */
} slave_thread_param_t;


typedef void (*p_func_handler)(slave_thread_param_t*);


#endif /* __SLAVE_THREAD_DEFS_H */
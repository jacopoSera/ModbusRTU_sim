// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Jacopo Serafin
#define _DEFAULT_SOURCE

#include <stdio.h>
#include <errno.h>  // TODO: Implement errno
#include <unistd.h>
#include <signal.h>
#include <stdbool.h>
#include <stdlib.h>
#include <pthread.h>
#include <stdatomic.h>
#include "modbus/modbus-rtu.h"
#include "slave_registers_def.h"
#include "slave_thread_defs.h"
#include "../com.h"
#include "parse_config.h"


#define SLAVE_NUM       1
#define PATH_MAX_DIM    32

// FIXME: N-contexts for N-slaves !!!

void sigint_handler(int signal);
void slave_thread_handler_0(slave_thread_param_t* ctx);
//void slave_thread_handler_1(slave_thread_param_t* ctx);


bool clean_exit_flag = false;
mb_param_t conn_param = {
    .baudrate = 9600,
    .data_bit = 8,
    .stop_bit = 1,
    .parity = 'N',
    .device_port = "/dev/pts/6"
};


pthread_t slave_pool[SLAVE_NUM] = {0};
p_func_handler func[SLAVE_NUM] = {
    slave_thread_handler_0,
    //slave_thread_handler_1
};

atomic_bool termination_request = false;


int main(int argc, char* argv[])
{
    bool cleanup_flag = false;
    int ret = -1;

    // Process Setup
    struct sigaction act = {0};

    act.sa_handler = &sigint_handler;

    sigaction(SIGINT, &act, NULL);
    // --------------------------------------- //

    /**
     * Parse cmd args:
     * path to yml files must be provided.
     * n tasks will be created based on number of
     * files found in directory 
     * (n<=N, otherwise only N tasks will be created)
     */
    char path_str[PATH_MAX_DIM] = {0};
    ret = ParseArgs(argc, argv, path_str, PATH_MAX_DIM);
    if(ret != 0)
    {
        return -1;
    }
    // TODO: ...
    

#if 0
    slave_thread_param_t slave_param = {0};
    pthread_mutex_init(&slave_param.mtx, NULL);
    pthread_cond_init(&slave_param.cond_var, NULL);
    slave_param.start_req = false;

    /**
     * Parse input files in order:
     * task 0 <-> file 0 (first read)
     * Every task receives a ptr to parsed config
     */
    // TODO: ...


    int ret = InitModbusSlaveNode(&slave_param.mb_ctx, &conn_param);
    if(ret != 0)
    {
        fprintf(stderr, "Intialization failed\n");
        modbus_free(slave_param.mb_ctx);
        return -1;
    }

    // Modbus context must be initialized
    for(uint8_t i=0; i<SLAVE_NUM; i++)
    {
        ret = pthread_create(&slave_pool[i], NULL, (void*)func[i], (void*)&slave_param);
        if(ret != 0)
        {
            fprintf(stderr, "pthread_create %d failed\n", i);
            cleanup_flag = true;
        } 
    }
    if(cleanup_flag == true)
    {
        modbus_free(slave_param.mb_ctx);
        return -1;
    }

    modbus_set_debug(slave_param.mb_ctx, 0);

    // Start all waiting threads
    pthread_mutex_lock(&slave_param.mtx);
    slave_param.start_req = true;
    pthread_cond_broadcast(&slave_param.cond_var);
    pthread_mutex_unlock(&slave_param.mtx);
    printf("Main_Thread: Sent start\n");

    while(1)
    {
        if(clean_exit_flag == true) // maybe protected with mutex
        {
            // Notify termination
            atomic_store_explicit(&termination_request, true, memory_order_release);

            // Wait for termination
            for(uint8_t i=0; i<SLAVE_NUM; i++)
            {
                pthread_join(slave_pool[i], NULL);
            }

            // Cleanup
            pthread_mutex_destroy(&slave_param.mtx);
            pthread_cond_destroy(&slave_param.cond_var);
            modbus_free(slave_param.mb_ctx);

            break;
        }
        else
        {
            usleep(10000);  //10ms
        }
    }
#endif

    printf("\nExit request received\n");
    return 0;
}



void sigint_handler(int signal)
{
    if (signal == SIGINT)
    {
        clean_exit_flag = true;
    }  
}



// TODO: Handle retvals
void slave_thread_handler_0(slave_thread_param_t* ctx)
{
    const char* TAG = "Slave_Thread_0";
    uint8_t slave_address = 10;
    int ret = -1;
    uint8_t req[MODBUS_MAX_ADU_LENGTH] = {0};   // Receive buffer
    modbus_mapping_t* slave_map = {0};

    if(ctx == NULL)
    {
        fprintf(stderr, "%s: invalid args\n", TAG);
        pthread_exit(0);
    }
        
    
    // Wait for sync from main thread
    pthread_mutex_lock(&ctx->mtx);
    while(ctx->start_req == false)
        pthread_cond_wait(&ctx->cond_var, &ctx->mtx);
    pthread_mutex_unlock(&ctx->mtx);

    printf("%s: Receive start from main\n", TAG);


    // Set address for this slave
    ret = modbus_set_slave(ctx->mb_ctx, slave_address);
    if(ret != 0)
    {
        fprintf(stderr, "%s: Failed to set address, %s\n", 
                        TAG, modbus_strerror(errno));
        
        pthread_exit(0);
    }

    printf("%s: Intialized address %d\n", TAG, slave_address);


    // Init modbus map for this thread (device)

    // Zero is a valid return value
    uint16_t bits_num = GetBitsArrayLenght();
    uint16_t input_bits_num = GetInputBitsArrayLenght();
    uint16_t registers_num = GetRegistersArrayLenght();
    uint16_t input_registers_num = GetInputRegistersArrayLenght();

    ret = InitModbusMapping(&slave_map, 
                                bits_num, 
                                input_bits_num, 
                                registers_num, 
                                input_registers_num);
    if(ret != 0)
    {
        modbus_mapping_free(slave_map);
        pthread_exit(0);
    }

    
    // check termination request
    while(!atomic_load_explicit(&termination_request, memory_order_acquire))    
    {
        int req_length = SlavePollReceive(ctx->mb_ctx, req);

        if(req_length > 0)
        {
            // Reply
            ret = modbus_reply(ctx->mb_ctx, req, req_length, slave_map);
            if(ret == -1)
            {
                fprintf(stderr, "%s\n", modbus_strerror(errno));
            }
            else
            {
                printf("Response sent. Lenght is %d\n", ret);
            }
        }
        
        usleep(1000);  //1ms
    }

    // ctx is freed from main thread.
    // Here only cleanup from memory allocated from this thread.

    pthread_exit(0);
}
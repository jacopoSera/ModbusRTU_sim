#ifndef __COM_H
#define __COM_H

#define PATH_MAX_DIM    32
#define THREAD_NAME_DIM 16

#define UNUSED(x)   (void)x

typedef enum
{
    MB_PARITY_NONE = 'N',
    MB_PARITY_EVEN = 'E',
    MB_PARITY_ODD = 'O'
} mb_parity_t;


typedef struct mb_param_t
{
    int baudrate;
    mb_parity_t parity;
    int data_bit;
    int stop_bit;
    char device_port[PATH_MAX_DIM]; 
} mb_param_t;


#endif /* __COM_H */
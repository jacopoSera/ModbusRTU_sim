#ifndef __COM_H
#define __COM_H

typedef struct mb_param_t
{
    int baudrate;
    char parity;
    int data_bit;
    int stop_bit;
    const char* device_port; 
} mb_param_t;


#endif /* __COM_H */
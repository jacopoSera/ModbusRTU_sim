#include <stdio.h>
#include <errno.h>
#include <unistd.h>
#include "modbus/modbus-rtu.h"

int main(int argc, char* argv[])
{
    modbus_t* context = NULL;
    int baudrate = 9600;
    char parity = 'N';
    int data_bit = 8;
    int stop_bit = 1;
    const char* device = "/dev/pts/6";  // Altra end a /dev/pts/7


    context = modbus_new_rtu(device, baudrate, parity, data_bit, stop_bit);
    if(context ==  NULL)
    {
        fprintf(stderr, "Modbus master context creation failed: %s\n", 
                modbus_strerror(errno));
        
        return -1;
    }

    if(modbus_connect(context) != 0)
    {
        fprintf(stderr, "Connection to modbus master failed: %s", modbus_strerror(errno));
        modbus_free(context);
        return -1;
    }

    if(modbus_set_slave(context, 10) != 0)
    {
        fprintf(stderr, "Set slave failed: %s", modbus_strerror(errno));
        modbus_free(context);
        return -1;
    }


    sleep(1);

    modbus_free(context);

    return 0;
}
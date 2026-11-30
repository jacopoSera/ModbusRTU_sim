BUILD_DIR=build
OUT_DIR=output
SRC_DIR=src
CC=gcc
CC_FLAGS=-std=c17 -Wall -Wextra -Wconversion
CC_LIB_FLAGS=$(shell pkg-config --cflags libmodbus) # For libmodbus
LD_LIB_FLAGS=$(shell pkg-config --libs libmodbus) # For libmodbus


all: mb_master_driver mb_slave_simulator
	

mb_slave_simulator: $(BUILD_DIR)/driver_slaves.o build
	$(CC) $(CC_FLAGS) $(CC_LIB_FLAGS) -g $(BUILD_DIR)/*.o $(LD_LIB_FLAGS) -o $@

mb_master_driver: $(BUILD_DIR)/driver_master.o build
	$(CC) $(CC_FLAGS) $(CC_LIB_FLAGS) -g $(BUILD_DIR)/*.o $(LD_LIB_FLAGS) -o $@

$(BUILD_DIR)/driver_master.o: $(SRC_DIR)/driver_master.c $(BUILD_DIR)/master_shell.o build
	$(CC) $(CC_FLAGS) $(CC_LIB_FLAGS) -c $(SRC_DIR)/driver_master.c -o $@

$(BUILD_DIR)/master_shell.o: $(SRC_DIR)/master_shell.c $(SRC_DIR)/master_shell.h build
	$(CC) $(CC_FLAGS) -c $(SRC_DIR)/master_shell.c -o $@

$(BUILD_DIR)/driver_slaves.o: $(SRC_DIR)/driver_slaves.c build
	$(CC) $(CC_FLAGS) $(CC_LIB_FLAGS) -c $(SRC_DIR)/driver_slaves.c -o $@


build:
	mkdir -p $(BUILD_DIR)

clean:
	rm -f $(BUILD_DIR)/*.o
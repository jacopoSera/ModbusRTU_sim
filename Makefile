BUILD_DIR=build
SRC_DIR_MASTER=src/master
SRC_DIR_SLAVES=src/slaves
CC=gcc
CC_FLAGS=-std=gnu17 -Wall -Wextra -Wconversion -DLOG_LEVEL=1#-DDEBUG
CC_LIB_FLAGS=$(shell pkg-config --cflags libmodbus)
LD_LIB_FLAGS+=$(shell pkg-config --libs libmodbus) libcyaml/build/release/libcyaml.a -lyaml
DEBUG_FLAGS=-DDEBUG # TODO: 2 builds
RELEASE_FLAGS=

TARGET_MASTER=mb_master_driver
TARGET_SLAVES=mb_slave_simulator


MASTER_OBJS := $(BUILD_DIR)/driver_master.o $(BUILD_DIR)/master_shell.o $(BUILD_DIR)/func_master.o
SLAVE_OBJS  := $(BUILD_DIR)/driver_slaves.o $(BUILD_DIR)/slave_registers_def.o $(BUILD_DIR)/parse_config.o $(BUILD_DIR)/log.o

###############################################################################


all: $(TARGET_MASTER) $(TARGET_SLAVES)
	
# Target link
$(TARGET_SLAVES): $(BUILD_DIR)/driver_slaves.o build
	$(CC) $(CC_FLAGS) $(CC_LIB_FLAGS) -g $(SLAVE_OBJS) $(LD_LIB_FLAGS) -o $@

$(TARGET_MASTER): $(BUILD_DIR)/driver_master.o build
	$(CC) $(CC_FLAGS) $(CC_LIB_FLAGS) -g $(MASTER_OBJS) $(LD_LIB_FLAGS) -o $@


# Master compile
$(BUILD_DIR)/driver_master.o: $(SRC_DIR_MASTER)/driver_master.c $(BUILD_DIR)/master_shell.o $(BUILD_DIR)/func_master.o build
	$(CC) $(CC_FLAGS) $(CC_LIB_FLAGS) -c $(SRC_DIR_MASTER)/driver_master.c -o $@

$(BUILD_DIR)/master_shell.o: $(SRC_DIR_MASTER)/master_shell.c $(SRC_DIR_MASTER)/master_shell.h build
	$(CC) $(CC_FLAGS) -c $(SRC_DIR_MASTER)/master_shell.c -o $@

$(BUILD_DIR)/func_master.o: $(SRC_DIR_MASTER)/func_master.c $(SRC_DIR_MASTER)/func_master.h build
	$(CC) $(CC_FLAGS) -c $(SRC_DIR_MASTER)/func_master.c -o $@


# Slaves compile
$(BUILD_DIR)/driver_slaves.o: $(SRC_DIR_SLAVES)/driver_slaves.c $(BUILD_DIR)/slave_registers_def.o $(BUILD_DIR)/parse_config.o $(BUILD_DIR)/log.o build
	$(CC) $(CC_FLAGS) $(CC_LIB_FLAGS) -c $(SRC_DIR_SLAVES)/driver_slaves.c -o $@

$(BUILD_DIR)/slave_registers_def.o: $(SRC_DIR_SLAVES)/slave_registers_def.c build
	$(CC) $(CC_FLAGS) $(CC_LIB_FLAGS) -c $(SRC_DIR_SLAVES)/slave_registers_def.c -o $@

$(BUILD_DIR)/parse_config.o: $(SRC_DIR_SLAVES)/parse_config.c build
	$(CC) $(CC_FLAGS) $(CC_LIB_FLAGS) -c $(SRC_DIR_SLAVES)/parse_config.c -o $@

$(BUILD_DIR)/log.o: src/log.c build
	$(CC) $(CC_FLAGS) $(CC_LIB_FLAGS) -c src/log.c -o $@


build:
	mkdir -p $(BUILD_DIR)

clean:
	rm -f $(BUILD_DIR)/*.o $(TARGET_MASTER) $(TARGET_SLAVES)
BUILD_DIR=build
OUT_DIR=output
SRC_DIR=src
CC=gcc
CC_FLAGS=-std=c17
CC_LIB_FLAGS=$(shell pkg-config --cflags libmodbus) # Per la libmodbus
LD_LIB_FLAGS=$(shell pkg-config --libs libmodbus) # Per la libmodbus


all: mb_driver
	

mb_driver: $(BUILD_DIR)/driver.o
	$(CC) $(CC_FLAGS) $(CC_LIB_FLAGS) -g $(BUILD_DIR)/driver.o $(LD_LIB_FLAGS) -o mb_driver

$(BUILD_DIR)/driver.o: $(SRC_DIR)/driver.c
	$(CC) $(CC_FLAGS) $(CC_LIB_FLAGS) -c $(SRC_DIR)/driver.c -o $(BUILD_DIR)/driver.o

clean:
	rm -f $(BUILD_DIR)/*.o
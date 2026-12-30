# Modbus RTU Slaves Simulator

![version](https://img.shields.io/badge/version-1.0.0-green)

Tools that simulates `N` Modbus RTU slave devices.

## Description

This tool provides the possibility to simulate N slave Modbus RTU devices, in order to test the correct behaviour of a master device.

Each slave is represented by a dedicated thread that waits for requests from a master device. The non-blocking loop is super simple and implemented with a short timeout on receive call (as I said, super simple).

Register map is defined in the source code (and not read from a file for example), and handles all 4 types of Modbus registers.

The intended use of this tools is to connect an USB to RS-485 converter to the PC and use that to interface with the real world.

It's written in C because... why not :P?


## Requirements

This tools leverages `libmodbus` version 3.2.0 and `libcyaml` version 1.4.2.

It uses POSIX-specific libraries. Behaviour on Windows system is not tested.


## Features

* Serial communication parameters and modbus register parsed from .yml files (with libcyaml)
* Basic logging over terminal (file logging not supported)
* Support for FC01, FC02, FC03, FC04, FC05, FC06


## Motivation

It's common to me to work with embedded devices that handles Modbus RTU communication over RS-485, but rarely I can setup all devices needed in the bus (and often I don't have the devices at all). In this way, I can simulate everything and test the correct behaviour of the business logic, based on data exchanged on the bus.


## Limitations

* Registers must start from 0 and must be contiguos
* Not all modbus function codes available
* Currently supporting only 1 slave ( **_WIP_** )


## LICENSE
See `LICENSE.md`
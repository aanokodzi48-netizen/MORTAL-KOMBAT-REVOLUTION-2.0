#include "genesis.h"

/* Custom Mega Drive cartridge header for REVOLUTION 2.0 Demo 0.1. */
__attribute__((externally_visible))
const ROMHeader rom_header = {
    "SEGA MEGA DRIVE ",
    "(C)2026 MKR2.0  ",
    "MORTAL KOMBAT: REVOLUTION 2.0                   ",
    "MORTAL KOMBAT: REVOLUTION 2.0                   ",
    "GM 00000000-00",
    0x0000,
    "JD              ",
    0x00000000,
    0x000FFFFF,
    0xE0FF0000,
    0xE0FFFFFF,
    "RA",
    0xF820,
    0x00200000,
    0x0020FFFF,
    "            ",
    "DEMO 0.1 - START SCREEN                 ",
    "JUE             "
};

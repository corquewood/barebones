#ifndef BUS_H
#define BUS_H

#include <stdint.h>
#include "cpu.h"


struct bus {
        struct cpu *cpu;
        uint8_t memory[0x800];
};


void bus_init(struct bus *bus);
uint8_t bus_read(struct bus *bus, uint16_t addr);
void bus_write(struct bus *bus, uint16_t addr, uint8_t data);

#endif /* BUS_H */

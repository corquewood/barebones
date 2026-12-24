#include "bus.h"
#include <string.h>


void bus_init(struct bus *bus)
{
        memset(bus->memory, 0, sizeof(bus->memory));
}

uint8_t bus_read(struct bus *bus, uint16_t addr)
{
        if (addr >= 0x0000 && addr <= 0x800)
                return bus->memory[addr];
        return 0x00;
}

void bus_write(struct bus *bus, uint16_t addr, uint8_t data)
{
        if (addr >= 0x0000 && addr <= 0x800)
                bus->memory[addr] = data;
}
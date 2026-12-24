#include "cpu.h"
#include "bus.h"


void cpu_connectbus(struct cpu *cpu, struct bus *bus)
{
        cpu->bus = bus;
}

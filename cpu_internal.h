#ifndef CPU_INTERNAL_H
#define CPU_INTERNAL_H

#include <stdint.h>
#include <stdbool.h>
#include "cpu.h"
#include "bus.h"

static inline
uint8_t cpu_read(struct cpu *cpu, uint16_t addr)
{
        return bus_read(cpu->bus, addr);
}

static inline
void cpu_write(struct cpu *cpu, uint16_t addr, uint8_t data)
{
        bus_write(cpu->bus, addr, data);
}

static inline
void cpu_reset(struct cpu *cpu)
{
        cpu->pc = (0xFFFD << 8) | 0xFFFC;
}

static inline
uint8_t cpu_getflag(struct cpu *cpu, enum flags_cpu flag)
{
        return !!(cpu->status & flag);
}

static inline
void cpu_setflag(struct cpu *cpu, enum flags_cpu flag, bool value)
{
        if (value) {
                cpu->status |= flag;
        } else {
                cpu->status &= (uint8_t)~flag;
        }
}


#endif /* CPU_INTERNAL_H */
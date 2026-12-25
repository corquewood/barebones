#include "cpu.h"
#include "cpu_internal.h"
#include "bus.h"

#include <stdbool.h>


void cpu_connectbus(struct cpu *cpu, struct bus *bus)
{
        cpu->bus = bus;
}

void cpu_tick(struct cpu *cpu)
{
        if (cpu->remaining_cycles == 0) {
                cpu->curr_opcode = cpu_read(cpu, cpu->pc);
                cpu->pc++;
                cpu->remaining_cycles = instruction_table[cpu->curr_opcode].cycles_required;
                // cpu_resolve_address(cpu);
        }

        cpu->total_cycles--;
}

bool cpu_resolve_address(struct cpu *cpu, enum addr_mode_cpu mode)
{
        switch (mode) {
                case ADDR_MODE_IMPLIED: {
                        cpu->data_fetched = cpu->acc;
                        return false;
                }
                case ADDR_MODE_IMMEDIATE: {
                        cpu->addr_abs = cpu->pc++;
                        return false;
                }
                case ADDR_MODE_ZEROPAGE: {
                        cpu->addr_abs = cpu_read(cpu, cpu->pc);
                        cpu->pc++;
                        return false;
                }
                case ADDR_MODE_ZEROPAGE_X: {
                        cpu->addr_abs = cpu_read(cpu, cpu->pc) + cpu->x;
                        cpu->pc++;
                        return false;
                }
                case ADDR_MODE_ZEROPAGE_Y: {
                        cpu->addr_abs = cpu_read(cpu, cpu->pc) + cpu->y;
                        cpu->pc++;
                        return false;
                }
                case ADDR_MODE_ABSOLUTE: {
                        uint8_t low = cpu_read(cpu, cpu->pc);
                        cpu->pc++;
                        uint8_t high = cpu_read(cpu, cpu->pc);
                        cpu->pc++;

                        cpu->addr_abs = (high << 8) | low;
                        return false;
                }
                case ADDR_MODE_ABSOLUTE_X: {
                        uint8_t low = cpu_read(cpu, cpu->pc);
                        cpu->pc++;
                        uint8_t high = cpu_read(cpu, cpu->pc);
                        cpu->pc++;

                        uint16_t base_addr = ((high << 8) | low);

                        cpu->addr_abs = base_addr + cpu->x;
                        if ((base_addr & 0xFF00) != (cpu->addr_abs & 0xFF00))
                                return true;
                        return false;
                }
                case ADDR_MODE_ABSOLUTE_Y: {
                        uint8_t low = cpu_read(cpu, cpu->pc);
                        cpu->pc++;
                        uint8_t high = cpu_read(cpu, cpu->pc);
                        cpu->pc++;

                        uint16_t base_addr = ((high << 8) | low);

                        cpu->addr_abs = base_addr + cpu->y;
                        if ((base_addr & 0xFF00) != (cpu->addr_abs & 0xFF00))
                                return true;
                        return false;
                }
                case ADDR_MODE_INDIRECT: {
                        uint8_t ptr_low = cpu_read(cpu, cpu->pc);
                        cpu->pc++;
                        uint8_t ptr_high = cpu_read(cpu, cpu->pc);
                        cpu->pc++;
                        uint16_t ptr = (ptr_high << 8) | ptr_low;

                        uint8_t dst_low = cpu_read(cpu, ptr);
                        uint8_t dst_high = cpu_read(cpu, ptr+1);

                        if (ptr_low == 0xFF)
                                dst_high = cpu_read(cpu, ptr & 0xFF00);

                        cpu->addr_abs = (dst_high << 8) | dst_low;
                        return false;
                }
                case ADDR_MODE_INDIRECT_X: {
                        uint8_t op = cpu_read(cpu, cpu->pc);
                        cpu->pc++;
                        uint8_t opx = op + cpu->x;

                        uint8_t opx_low = cpu_read(cpu, opx);
                        uint8_t opx_high = cpu_read(cpu, (opx + 1) & 0xFF);

                        cpu->addr_abs = (opx_high << 8) | opx_low;
                        return false;

                }
                case ADDR_MODE_INDIRECT_Y: {
                        uint8_t op = cpu_read(cpu, cpu->pc);
                        cpu->pc++;

                        uint8_t op_low = cpu_read(cpu, op);
                        uint8_t op_high = cpu_read(cpu, (op + 1) & 0xFF);

                        uint16_t base_addr = (op_high << 8) | op_low;

                        cpu->addr_abs = base_addr + cpu->y;
                        if ((cpu->addr_abs & 0xFF00) != (op_high << 8))
                                return true;
                        return false;
                }
                case ADDR_MODE_RELATIVE: {
                        cpu->addr_rel = cpu_read(cpu, cpu->pc);
                        cpu->pc++;
                        return false;
                }
        }
}

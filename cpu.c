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

                struct instruction *ins = &instruction_table[cpu->curr_opcode];
                bool addr_extra = cpu_resolve_address(cpu, ins->addr_mode);
                bool op_extra = ins->operation(cpu);
                
                cpu->remaining_cycles = ins->cycles_required + (addr_extra && op_extra);
        }
        
        cpu->remaining_cycles--;
        cpu->total_cycles++;
}

void cpu_reset(struct cpu *cpu)
{
        cpu->acc = 0;
        cpu->x = 0;
        cpu->y = 0;
        cpu->sp = 0xFD;
        cpu->status = FLAG_INTR_DISABLE | FLAG_UNUSED;

        cpu->addr_abs = 0xFFFC;
        uint8_t low = cpu_read(cpu, cpu->addr_abs);
        uint8_t high = cpu_read(cpu, cpu->addr_abs + 1);

        cpu->pc = (high << 8) | low;

        cpu->addr_abs = 0x0000;
        cpu->addr_rel = 0x0000;
        cpu->data_fetched = 0x00;

        cpu->remaining_cycles = 8;
}

void cpu_irq(struct cpu *cpu)
{
        if (cpu_getflag(cpu, FLAG_INTR_DISABLE) == 0) {
                cpu_write(cpu, 0x100 + cpu->sp, (cpu->pc >> 8) & 0xFF);
                cpu->sp--;
                cpu_write(cpu, 0x100 + cpu->sp, cpu->pc & 0xFF);
                cpu->sp--;

                cpu_setflag(cpu, FLAG_BREAK, 0);
                cpu_setflag(cpu, FLAG_UNUSED, 1);
                cpu_write(cpu, 0x100 + cpu->sp, cpu->status);
                cpu->sp--;
                cpu_setflag(cpu, FLAG_INTR_DISABLE, 1);

                cpu->addr_abs = 0xFFFE;
                uint8_t low = cpu_read(cpu, cpu->addr_abs);
                uint8_t high = cpu_read(cpu, cpu->addr_abs + 1);
                cpu->pc = (high << 8) | low;

                cpu->remaining_cycles = 7;
        }
}

void cpu_nmi(struct cpu *cpu)
{
        cpu_write(cpu, 0x100 + cpu->sp, (cpu->pc >> 8) & 0xFF);
        cpu->sp--;
        cpu_write(cpu, 0x100 + cpu->sp, cpu->pc & 0xFF);
        cpu->sp--;

        cpu_setflag(cpu, FLAG_BREAK, 0);
        cpu_setflag(cpu, FLAG_UNUSED, 1);
        cpu_write(cpu, 0x100 + cpu->sp, cpu->status);
        cpu->sp--;
        cpu_setflag(cpu, FLAG_INTR_DISABLE, 1);

        cpu->addr_abs = 0xFFFA;
        uint8_t low = cpu_read(cpu, cpu->addr_abs);
        uint8_t high = cpu_read(cpu, cpu->addr_abs + 1);
        cpu->pc = (high << 8) | low;

        cpu->remaining_cycles = 7;
}


uint8_t cpu_fetch(struct cpu *cpu)
{
        if (instruction_table[cpu->curr_opcode].addr_mode != ADDR_MODE_IMPLIED)
                cpu->data_fetched = cpu_read(cpu, cpu->addr_abs);
        return cpu->data_fetched;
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


bool op_AND(struct cpu *cpu)
{
        cpu_fetch(cpu);
        cpu->acc &= cpu->data_fetched;
        cpu_setflag(cpu, FLAG_ZERO, cpu->acc == 0x00);
        cpu_setflag(cpu, FLAG_NEGATIVE, cpu->acc & 0x80);
        return true;
}

bool op_BCS(struct cpu *cpu)
{
        if (cpu_getflag(cpu, FLAG_CARRY) == 1) {
                cpu->remaining_cycles++;
                cpu->addr_abs = cpu->pc + cpu->addr_rel;

                if ((cpu->addr_abs & 0xFF00) != (cpu->pc & 0xFF00))
                        cpu->remaining_cycles++;

                cpu->pc = cpu->addr_abs;             
        }

        return false;
}

bool op_BCC(struct cpu *cpu)
{
        if (cpu_getflag(cpu, FLAG_CARRY) == 0) {
                cpu->remaining_cycles++;
                cpu->addr_abs = cpu->pc + cpu->addr_rel;

                if ((cpu->addr_abs & 0xFF00) != (cpu->pc & 0xFF00))
                        cpu->remaining_cycles++;
                        
                cpu->pc = cpu->addr_abs;
        }
        
        return false;
}

bool op_BEQ(struct cpu *cpu)
{
        if (cpu_getflag(cpu, FLAG_ZERO) == 1) {
                cpu->remaining_cycles++;
                cpu->addr_abs = cpu->pc + cpu->addr_rel;

                if ((cpu->addr_abs & 0xFF00) != (cpu->pc & 0xFF00))
                        cpu->remaining_cycles++;
                
                cpu->pc = cpu->addr_abs;
        }

        return false;
}

bool op_BMI(struct cpu *cpu)
{
        if (cpu_getflag(cpu, FLAG_NEGATIVE) == 1) {
                cpu->remaining_cycles++;
                cpu->addr_abs = cpu->pc + cpu->addr_rel;
                
                if ((cpu->addr_abs & 0xFF00) != (cpu->pc & 0xFF00))
                        cpu->remaining_cycles++;

                cpu->pc = cpu->addr_abs;
        }

        return false;
}

bool op_BNE(struct cpu *cpu)
{
        if (cpu_getflag(cpu, FLAG_ZERO) == 0) {
                cpu->remaining_cycles++;
                cpu->addr_abs = cpu->pc + cpu->addr_rel;

                if ((cpu->addr_abs) & 0xFF00 != (cpu->pc & 0xFF00))
                        cpu->remaining_cycles++;

                cpu->pc = cpu->addr_abs;
        }

        return false;
}

bool op_BPL(struct cpu *cpu)
{
        if (cpu_getflag(cpu, FLAG_NEGATIVE) == 0) {
                cpu->remaining_cycles++;
                cpu->addr_abs = cpu->pc + cpu->addr_rel;

                if ((cpu->addr_abs) & 0xFF00 != (cpu->pc & 0xFF00))
                        cpu->remaining_cycles++;

                cpu->pc = cpu->addr_abs;
        }

        return false;
}

bool op_BVC(struct cpu *cpu)
{
        if (cpu_getflag(cpu, FLAG_OVERFLOW) == 0) {
                cpu->remaining_cycles++;
                cpu->addr_abs = cpu->pc + cpu->addr_rel;

                if ((cpu->addr_abs) & 0xFF00 != (cpu->pc & 0xFF00))
                        cpu->remaining_cycles++;

                cpu->pc = cpu->addr_abs;
        }

        return false;
}

bool op_BVS(struct cpu *cpu)
{
        if (cpu_getflag(cpu, FLAG_OVERFLOW) == 1) {
                cpu->remaining_cycles++;
                cpu->addr_abs = cpu->pc + cpu->addr_rel;

                if ((cpu->addr_abs) & 0xFF00 != (cpu->pc & 0xFF00))
                        cpu->remaining_cycles++;

                cpu->pc = cpu->addr_abs;
        }

        return false;
}

bool op_CLC(struct cpu *cpu)
{
        cpu_setflag(cpu, FLAG_CARRY, false);
        return false;
}

bool op_CLD(struct cpu *cpu)
{
        cpu_setflag(cpu, FLAG_DECIMAL, false);
        return false;
}

// due for refactor
bool op_ADC(struct cpu *cpu)
{
        cpu_fetch(cpu);
        uint16_t result = (uint16_t)cpu->acc + (uint16_t)cpu->data_fetched + (uint16_t)cpu_getflag(cpu, FLAG_CARRY);

        cpu_setflag(cpu, FLAG_CARRY, result > 255);
        cpu_setflag(cpu, FLAG_ZERO, (result & 0xFF) == 0);
        cpu_setflag(cpu, FLAG_NEGATIVE, result & 0x80);
        cpu_setflag(cpu, FLAG_OVERFLOW, ((uint16_t)cpu->acc^(uint16_t)result) & (~((uint16_t)cpu->acc^(uint16_t)cpu->data_fetched) & 0x80));

        cpu->acc = result & 0xFF;
        return true;
}

// due for refactor
bool op_SBC(struct cpu *cpu)
{
        cpu_fetch(cpu);
        uint16_t value = ((uint16_t)cpu->data_fetched) ^ 0x00FF;
        uint16_t result = (uint16_t)cpu->acc + value + (uint16_t)cpu_getflag(cpu, FLAG_CARRY);

        cpu_setflag(cpu, FLAG_CARRY, result > 255);
        cpu_setflag(cpu, FLAG_ZERO, (result & 0xFF) == 0);
        cpu_setflag(cpu, FLAG_NEGATIVE, result & 0x80);
        cpu_setflag(cpu, FLAG_OVERFLOW, (result ^ (uint16_t)cpu->acc) & (result ^ value) & 0x80);
        
        cpu->acc = result & 0xFF;
        return true;
}

bool op_PHA(struct cpu *cpu)
{
        cpu_write(cpu, 0x100 + cpu->sp, cpu->acc);
        cpu->sp--;
        return false;
}

bool op_PLA(struct cpu *cpu)
{
        cpu->sp++;
        cpu->acc = cpu_read(cpu, 0x100 + cpu->sp);
        cpu_setflag(cpu, FLAG_ZERO, cpu->acc == 0x00);
        cpu_setflag(cpu, FLAG_NEGATIVE, cpu->acc & 0x80);
        return false;
}

bool op_RTI(struct cpu *cpu)
{
        cpu->sp++;
        cpu->status = cpu_read(cpu, 0x100 + cpu->sp);
        cpu->status &= (~FLAG_BREAK);
        cpu->status &= (~FLAG_UNUSED);

        cpu->sp++;
        cpu->pc = (uint16_t)cpu_read(cpu, 0x100 + cpu->sp);
        cpu->sp++;
        cpu->pc |= (uint16_t)cpu_read(cpu, 0x100 + cpu->sp) << 8;
        return false;
}

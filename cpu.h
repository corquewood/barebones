#include <stdint.h>
#include <stdbool.h>


enum flags_cpu {
        FLAG_CARRY = (1 << 0),
        FLAG_ZERO  = (1 << 1),
        FLAG_INTR_DISABLE = (1 << 2),
        FLAG_DECIMAL = (1 << 3), // unused
        FLAG_BREAK  = (1 << 4),
        FLAG_UNUSED = (1 << 5),
        FLAG_OVERFLOW = (1 << 6),
        FLAG_NEGATIVE = (1 << 7),
};

enum addr_mode_cpu {
        ADDR_MODE_IMPLIED,
        ADDR_MODE_ACCUMULATOR,
        ADDR_MODE_IMMEDIATE,
        ADDR_MODE_ZEROPAGE,
        ADDR_MODE_ZEROPAGE_X,
        ADDR_MODE_ZEROPAGE_Y,
        ADDR_MODE_RELATIVE,
        ADDR_MODE_ABSOLUTE,
        ADDR_MODE_ABSOLUTE_X,
        ADDR_MODE_ABSOLUTE_Y,
        ADDR_MODE_INDIRECT,
        ADDR_MODE_INDIRECT_X,
        ADDR_MODE_INDIRECT_Y,
};


struct cpu {
        uint64_t total_cycles;
        struct bus *bus;
        uint16_t pc;
        uint16_t addr_abs;
        int8_t addr_rel; 
        uint8_t  sp;
        uint8_t  acc;
        uint8_t  x;
        uint8_t  y;
        uint8_t status;
        uint8_t data_fetched;
        uint8_t curr_opcode;
        uint8_t remaining_cycles;
};


// cpu_fetch()?
void cpu_connectbus(struct cpu *cpu, struct bus *bus);
void cpu_tick(struct cpu *cpu);
void cpu_reset(struct cpu *cpu);
void cpu_irq(struct cpu *cpu);
void cpu_nmi(struct cpu *cpu);

bool cpu_resolve_address(struct cpu *cpu);


struct instruction {
        const char *name;
        uint8_t (*operation)(struct cpu *cpu, uint16_t operand_addr);
        enum addr_mode_cpu addr_mode;
        uint8_t cycles_required;
};


// INSTRUCTIONS
// returns whether the instruction 
// needs an additional cycle 
uint8_t op_INVALID(struct cpu *cpu, uint16_t operand_addr);

uint8_t op_ADC(struct cpu *cpu, uint16_t operand_addr);
uint8_t op_AND(struct cpu *cpu, uint16_t operand_addr);
uint8_t op_ASL(struct cpu *cpu, uint16_t operand_addr);

uint8_t op_BCC(struct cpu *cpu, uint16_t operand_addr);
uint8_t op_BCS(struct cpu *cpu, uint16_t operand_addr);
uint8_t op_BEQ(struct cpu *cpu, uint16_t operand_addr);
uint8_t op_BIT(struct cpu *cpu, uint16_t operand_addr);
uint8_t op_BMI(struct cpu *cpu, uint16_t operand_addr);
uint8_t op_BNE(struct cpu *cpu, uint16_t operand_addr);
uint8_t op_BPL(struct cpu *cpu, uint16_t operand_addr);
uint8_t op_BRK(struct cpu *cpu, uint16_t operand_addr);
uint8_t op_BVC(struct cpu *cpu, uint16_t operand_addr);
uint8_t op_BVS(struct cpu *cpu, uint16_t operand_addr);

uint8_t op_CLC(struct cpu *cpu, uint16_t operand_addr);
uint8_t op_CLD(struct cpu *cpu, uint16_t operand_addr);
uint8_t op_CLI(struct cpu *cpu, uint16_t operand_addr);
uint8_t op_CLV(struct cpu *cpu, uint16_t operand_addr);
uint8_t op_CMP(struct cpu *cpu, uint16_t operand_addr);
uint8_t op_CPX(struct cpu *cpu, uint16_t operand_addr);
uint8_t op_CPY(struct cpu *cpu, uint16_t operand_addr);

uint8_t op_DEC(struct cpu *cpu, uint16_t operand_addr);
uint8_t op_DEX(struct cpu *cpu, uint16_t operand_addr);
uint8_t op_DEY(struct cpu *cpu, uint16_t operand_addr);

uint8_t op_EOR(struct cpu *cpu, uint16_t operand_addr);

uint8_t op_INC(struct cpu *cpu, uint16_t operand_addr);
uint8_t op_INX(struct cpu *cpu, uint16_t operand_addr);
uint8_t op_INY(struct cpu *cpu, uint16_t operand_addr);

uint8_t op_JMP(struct cpu *cpu, uint16_t operand_addr);

uint8_t op_JSR(struct cpu *cpu, uint16_t operand_addr);

uint8_t op_LDA(struct cpu *cpu, uint16_t operand_addr);
uint8_t op_LDX(struct cpu *cpu, uint16_t operand_addr);
uint8_t op_LDY(struct cpu *cpu, uint16_t operand_addr);
uint8_t op_LSR(struct cpu *cpu, uint16_t operand_addr);

uint8_t op_NOP(struct cpu *cpu, uint16_t operand_addr);

uint8_t op_ORA(struct cpu *cpu, uint16_t operand_addr);

uint8_t op_PHA(struct cpu *cpu, uint16_t operand_addr);
uint8_t op_PHP(struct cpu *cpu, uint16_t operand_addr);
uint8_t op_PLA(struct cpu *cpu, uint16_t operand_addr);
uint8_t op_PLP(struct cpu *cpu, uint16_t operand_addr);

uint8_t op_ROL(struct cpu *cpu, uint16_t operand_addr);
uint8_t op_ROR(struct cpu *cpu, uint16_t operand_addr);
uint8_t op_RTI(struct cpu *cpu, uint16_t operand_addr);
uint8_t op_RTS(struct cpu *cpu, uint16_t operand_addr);

uint8_t op_SBC(struct cpu *cpu, uint16_t operand_addr);
uint8_t op_SEC(struct cpu *cpu, uint16_t operand_addr);
uint8_t op_SED(struct cpu *cpu, uint16_t operand_addr);
uint8_t op_SEI(struct cpu *cpu, uint16_t operand_addr);
uint8_t op_STA(struct cpu *cpu, uint16_t operand_addr);
uint8_t op_STX(struct cpu *cpu, uint16_t operand_addr);
uint8_t op_STY(struct cpu *cpu, uint16_t operand_addr);

uint8_t op_TAX(struct cpu *cpu, uint16_t operand_addr);
uint8_t op_TAY(struct cpu *cpu, uint16_t operand_addr);
uint8_t op_TSX(struct cpu *cpu, uint16_t operand_addr);
uint8_t op_TXA(struct cpu *cpu, uint16_t operand_addr);
uint8_t op_TXS(struct cpu *cpu, uint16_t operand_addr);
uint8_t op_TYA(struct cpu *cpu, uint16_t operand_addr);


struct instruction instruction_table[256] = {
        [0x00] = { .name="BRK", .operation=op_BRK, .addr_mode=ADDR_MODE_IMPLIED, .cycles_required=7 },
        [0x01] = { .name="ORA", .operation=op_ORA, .addr_mode=ADDR_MODE_INDIRECT_X, .cycles_required=6 },
        [0x02] = { .name="???", .operation=op_INVALID, .addr_mode=ADDR_MODE_IMPLIED, .cycles_required=0 },
        [0x03] = { .name="???", .operation=op_INVALID, .addr_mode=ADDR_MODE_IMPLIED, .cycles_required=0 },
        [0x04] = { .name="???", .operation=op_INVALID, .addr_mode=ADDR_MODE_IMPLIED, .cycles_required=0 },
        [0x05] = { .name="ORA", .operation=op_ORA, .addr_mode=ADDR_MODE_ZEROPAGE, .cycles_required=3 },
        [0x06] = { .name="ASL", .operation=op_ASL, .addr_mode=ADDR_MODE_ZEROPAGE, .cycles_required=5 },
        [0x07] = { .name="???", .operation=op_INVALID, .addr_mode=ADDR_MODE_IMPLIED, .cycles_required=0 },
        [0x08] = { .name="PHP", .operation=op_PHP, .addr_mode=ADDR_MODE_IMPLIED, .cycles_required=3 },
        [0x09] = { .name="ORA", .operation=op_ORA, .addr_mode=ADDR_MODE_IMMEDIATE, .cycles_required=2 },
        [0x0A] = { .name="ASL", .operation=op_ASL, .addr_mode=ADDR_MODE_ACCUMULATOR, .cycles_required=2 },
        [0x0B] = { .name="???", .operation=op_INVALID, .addr_mode=ADDR_MODE_IMPLIED, .cycles_required=0 },
        [0x0C] = { .name="???", .operation=op_INVALID, .addr_mode=ADDR_MODE_IMPLIED, .cycles_required=0 },
        [0x0D] = { .name="ORA", .operation=op_ORA, .addr_mode=ADDR_MODE_ABSOLUTE, .cycles_required=4 },
        [0x0E] = { .name="ASL", .operation=op_ASL, .addr_mode=ADDR_MODE_ABSOLUTE, .cycles_required=6 },
        [0x0F] = { .name="???", .operation=op_INVALID, .addr_mode=ADDR_MODE_IMPLIED, .cycles_required=0 },
        [0x10] = { .name="BPL", .operation=op_BPL, .addr_mode=ADDR_MODE_RELATIVE, .cycles_required=2 },
        [0x11] = { .name="ORA", .operation=op_ORA, .addr_mode=ADDR_MODE_INDIRECT_Y, .cycles_required=5 },
        [0x12] = { .name="???", .operation=op_INVALID, .addr_mode=ADDR_MODE_IMPLIED, .cycles_required=0 },
        [0x13] = { .name="???", .operation=op_INVALID, .addr_mode=ADDR_MODE_IMPLIED, .cycles_required=0 },
        [0x14] = { .name="???", .operation=op_INVALID, .addr_mode=ADDR_MODE_IMPLIED, .cycles_required=0 },
        [0x15] = { .name="ORA", .operation=op_ORA, .addr_mode=ADDR_MODE_ZEROPAGE_X, .cycles_required=4 },
        [0x16] = { .name="ASL", .operation=op_ASL, .addr_mode=ADDR_MODE_ZEROPAGE_X, .cycles_required=6 },
        [0x17] = { .name="???", .operation=op_INVALID, .addr_mode=ADDR_MODE_IMPLIED, .cycles_required=0 },
        [0x18] = { .name="CLC", .operation=op_CLC, .addr_mode=ADDR_MODE_IMPLIED, .cycles_required=2 },
        [0x19] = { .name="ORA", .operation=op_ORA, .addr_mode=ADDR_MODE_ABSOLUTE_Y, .cycles_required=4 },
        [0x1A] = { .name="???", .operation=op_INVALID, .addr_mode=ADDR_MODE_IMPLIED, .cycles_required=0 },
        [0x1B] = { .name="???", .operation=op_INVALID, .addr_mode=ADDR_MODE_IMPLIED, .cycles_required=0 },
        [0x1C] = { .name="???", .operation=op_INVALID, .addr_mode=ADDR_MODE_IMPLIED, .cycles_required=0 },
        [0x1D] = { .name="ORA", .operation=op_ORA, .addr_mode=ADDR_MODE_ABSOLUTE_X, .cycles_required=4 },
        [0x1E] = { .name="ASL", .operation=op_ASL, .addr_mode=ADDR_MODE_ABSOLUTE_X, .cycles_required=7 },
        [0x1F] = { .name="???", .operation=op_INVALID, .addr_mode=ADDR_MODE_IMPLIED, .cycles_required=0 },
        [0x20] = { .name="JSR", .operation=op_JSR, .addr_mode=ADDR_MODE_ABSOLUTE, .cycles_required=6 },
        [0x21] = { .name="AND", .operation=op_AND, .addr_mode=ADDR_MODE_INDIRECT_X, .cycles_required=6 },
        [0x22] = { .name="???", .operation=op_INVALID, .addr_mode=ADDR_MODE_IMPLIED, .cycles_required=0 },
        [0x23] = { .name="???", .operation=op_INVALID, .addr_mode=ADDR_MODE_IMPLIED, .cycles_required=0 },
        [0x24] = { .name="BIT", .operation=op_BIT, .addr_mode=ADDR_MODE_ZEROPAGE, .cycles_required=3 },
        [0x25] = { .name="AND", .operation=op_AND, .addr_mode=ADDR_MODE_ZEROPAGE, .cycles_required=3 },
        [0x26] = { .name="ROL", .operation=op_ROL, .addr_mode=ADDR_MODE_ZEROPAGE, .cycles_required=5 },
        [0x27] = { .name="???", .operation=op_INVALID, .addr_mode=ADDR_MODE_IMPLIED, .cycles_required=0 },
        [0x28] = { .name="PLP", .operation=op_PLP, .addr_mode=ADDR_MODE_IMPLIED, .cycles_required=4 },
        [0x29] = { .name="AND", .operation=op_AND, .addr_mode=ADDR_MODE_IMMEDIATE, .cycles_required=2 },
        [0x2A] = { .name="ROL", .operation=op_ROL, .addr_mode=ADDR_MODE_ACCUMULATOR, .cycles_required=2 },
        [0x2B] = { .name="???", .operation=op_INVALID, .addr_mode=ADDR_MODE_IMPLIED, .cycles_required=0 },
        [0x2C] = { .name="BIT", .operation=op_BIT, .addr_mode=ADDR_MODE_ABSOLUTE, .cycles_required=4 },
        [0x2D] = { .name="AND", .operation=op_AND, .addr_mode=ADDR_MODE_ABSOLUTE, .cycles_required=4 },
        [0x2E] = { .name="ROL", .operation=op_ROL, .addr_mode=ADDR_MODE_ABSOLUTE, .cycles_required=6 },
        [0x2F] = { .name="???", .operation=op_INVALID, .addr_mode=ADDR_MODE_IMPLIED, .cycles_required=0 },
        [0x30] = { .name="BMI", .operation=op_BMI, .addr_mode=ADDR_MODE_RELATIVE, .cycles_required=2 },
        [0x31] = { .name="AND", .operation=op_AND, .addr_mode=ADDR_MODE_INDIRECT_Y, .cycles_required=5 },
        [0x32] = { .name="???", .operation=op_INVALID, .addr_mode=ADDR_MODE_IMPLIED, .cycles_required=0 },
        [0x33] = { .name="???", .operation=op_INVALID, .addr_mode=ADDR_MODE_IMPLIED, .cycles_required=0 },
        [0x34] = { .name="???", .operation=op_INVALID, .addr_mode=ADDR_MODE_IMPLIED, .cycles_required=0 },
        [0x35] = { .name="AND", .operation=op_AND, .addr_mode=ADDR_MODE_ZEROPAGE_X, .cycles_required=4 },
        [0x36] = { .name="ROL", .operation=op_ROL, .addr_mode=ADDR_MODE_ZEROPAGE_X, .cycles_required=6 },
        [0x37] = { .name="???", .operation=op_INVALID, .addr_mode=ADDR_MODE_IMPLIED, .cycles_required=0 },
        [0x38] = { .name="SEC", .operation=op_SEC, .addr_mode=ADDR_MODE_IMPLIED, .cycles_required=2 },
        [0x39] = { .name="AND", .operation=op_AND, .addr_mode=ADDR_MODE_ABSOLUTE_Y, .cycles_required=4 },
        [0x3A] = { .name="???", .operation=op_INVALID, .addr_mode=ADDR_MODE_IMPLIED, .cycles_required=0 },
        [0x3B] = { .name="???", .operation=op_INVALID, .addr_mode=ADDR_MODE_IMPLIED, .cycles_required=0 },
        [0x3C] = { .name="???", .operation=op_INVALID, .addr_mode=ADDR_MODE_IMPLIED, .cycles_required=0 },
        [0x3D] = { .name="AND", .operation=op_AND, .addr_mode=ADDR_MODE_ABSOLUTE_X, .cycles_required=4 },
        [0x3E] = { .name="ROL", .operation=op_ROL, .addr_mode=ADDR_MODE_ABSOLUTE_X, .cycles_required=7 },
        [0x3F] = { .name="???", .operation=op_INVALID, .addr_mode=ADDR_MODE_IMPLIED, .cycles_required=0 },
        [0x40] = { .name="RTI", .operation=op_RTI, .addr_mode=ADDR_MODE_IMPLIED, .cycles_required=6 },
        [0x41] = { .name="EOR", .operation=op_EOR, .addr_mode=ADDR_MODE_INDIRECT_X, .cycles_required=6 },
        [0x42] = { .name="???", .operation=op_INVALID, .addr_mode=ADDR_MODE_IMPLIED, .cycles_required=0 },
        [0x43] = { .name="???", .operation=op_INVALID, .addr_mode=ADDR_MODE_IMPLIED, .cycles_required=0 },
        [0x44] = { .name="???", .operation=op_INVALID, .addr_mode=ADDR_MODE_IMPLIED, .cycles_required=0 },
        [0x45] = { .name="EOR", .operation=op_EOR, .addr_mode=ADDR_MODE_ZEROPAGE, .cycles_required=3 },
        [0x46] = { .name="LSR", .operation=op_LSR, .addr_mode=ADDR_MODE_ZEROPAGE, .cycles_required=5 },
        [0x47] = { .name="???", .operation=op_INVALID, .addr_mode=ADDR_MODE_IMPLIED, .cycles_required=0 },
        [0x48] = { .name="PHA", .operation=op_PHA, .addr_mode=ADDR_MODE_IMPLIED, .cycles_required=3 },
        [0x49] = { .name="EOR", .operation=op_EOR, .addr_mode=ADDR_MODE_IMMEDIATE, .cycles_required=2 },
        [0x4A] = { .name="LSR", .operation=op_LSR, .addr_mode=ADDR_MODE_ACCUMULATOR, .cycles_required=2 },
        [0x4B] = { .name="???", .operation=op_INVALID, .addr_mode=ADDR_MODE_IMPLIED, .cycles_required=0 },
        [0x4C] = { .name="JMP", .operation=op_JMP, .addr_mode=ADDR_MODE_ABSOLUTE, .cycles_required=3 },
        [0x4D] = { .name="EOR", .operation=op_EOR, .addr_mode=ADDR_MODE_ABSOLUTE, .cycles_required=4 },
        [0x4E] = { .name="LSR", .operation=op_LSR, .addr_mode=ADDR_MODE_ABSOLUTE, .cycles_required=6 },
        [0x4F] = { .name="???", .operation=op_INVALID, .addr_mode=ADDR_MODE_IMPLIED, .cycles_required=0 },
        [0x50] = { .name="BVC", .operation=op_BVC, .addr_mode=ADDR_MODE_RELATIVE, .cycles_required=2 },
        [0x51] = { .name="EOR", .operation=op_EOR, .addr_mode=ADDR_MODE_INDIRECT_Y, .cycles_required=5 },
        [0x52] = { .name="???", .operation=op_INVALID, .addr_mode=ADDR_MODE_IMPLIED, .cycles_required=0 },
        [0x53] = { .name="???", .operation=op_INVALID, .addr_mode=ADDR_MODE_IMPLIED, .cycles_required=0 },
        [0x54] = { .name="???", .operation=op_INVALID, .addr_mode=ADDR_MODE_IMPLIED, .cycles_required=0 },
        [0x55] = { .name="EOR", .operation=op_EOR, .addr_mode=ADDR_MODE_ZEROPAGE_X, .cycles_required=4 },
        [0x56] = { .name="LSR", .operation=op_LSR, .addr_mode=ADDR_MODE_ZEROPAGE_X, .cycles_required=6 },
        [0x57] = { .name="???", .operation=op_INVALID, .addr_mode=ADDR_MODE_IMPLIED, .cycles_required=0 },
        [0x58] = { .name="CLI", .operation=op_CLI, .addr_mode=ADDR_MODE_IMPLIED, .cycles_required=2 },
        [0x59] = { .name="EOR", .operation=op_EOR, .addr_mode=ADDR_MODE_ABSOLUTE_Y, .cycles_required=4 },
        [0x5A] = { .name="???", .operation=op_INVALID, .addr_mode=ADDR_MODE_IMPLIED, .cycles_required=0 },
        [0x5B] = { .name="???", .operation=op_INVALID, .addr_mode=ADDR_MODE_IMPLIED, .cycles_required=0 },
        [0x5C] = { .name="???", .operation=op_INVALID, .addr_mode=ADDR_MODE_IMPLIED, .cycles_required=0 },
        [0x5D] = { .name="EOR", .operation=op_EOR, .addr_mode=ADDR_MODE_ABSOLUTE_X, .cycles_required=4 },
        [0x5E] = { .name="LSR", .operation=op_LSR, .addr_mode=ADDR_MODE_ABSOLUTE_X, .cycles_required=7 },
        [0x5F] = { .name="???", .operation=op_INVALID, .addr_mode=ADDR_MODE_IMPLIED, .cycles_required=0 },
        [0x60] = { .name="RTS", .operation=op_RTS, .addr_mode=ADDR_MODE_IMPLIED, .cycles_required=6 },
        [0x61] = { .name="ADC", .operation=op_ADC, .addr_mode=ADDR_MODE_INDIRECT_X, .cycles_required=6 },
        [0x62] = { .name="???", .operation=op_INVALID, .addr_mode=ADDR_MODE_IMPLIED, .cycles_required=0 },
        [0x63] = { .name="???", .operation=op_INVALID, .addr_mode=ADDR_MODE_IMPLIED, .cycles_required=0 },
        [0x64] = { .name="???", .operation=op_INVALID, .addr_mode=ADDR_MODE_IMPLIED, .cycles_required=0 },
        [0x65] = { .name="ADC", .operation=op_ADC, .addr_mode=ADDR_MODE_ZEROPAGE, .cycles_required=3 },
        [0x66] = { .name="ROR", .operation=op_ROR, .addr_mode=ADDR_MODE_ZEROPAGE, .cycles_required=5 },
        [0x67] = { .name="???", .operation=op_INVALID, .addr_mode=ADDR_MODE_IMPLIED, .cycles_required=0 },
        [0x68] = { .name="PLA", .operation=op_PLA, .addr_mode=ADDR_MODE_IMPLIED, .cycles_required=4 },
        [0x69] = { .name="ADC", .operation=op_ADC, .addr_mode=ADDR_MODE_IMMEDIATE, .cycles_required=2 },
        [0x6A] = { .name="ROR", .operation=op_ROR, .addr_mode=ADDR_MODE_ACCUMULATOR, .cycles_required=2 },
        [0x6B] = { .name="???", .operation=op_INVALID, .addr_mode=ADDR_MODE_IMPLIED, .cycles_required=0 },
        [0x6C] = { .name="JMP", .operation=op_JMP, .addr_mode=ADDR_MODE_INDIRECT, .cycles_required=5 },
        [0x6D] = { .name="ADC", .operation=op_ADC, .addr_mode=ADDR_MODE_ABSOLUTE, .cycles_required=4 },
        [0x6E] = { .name="ROR", .operation=op_ROR, .addr_mode=ADDR_MODE_ABSOLUTE, .cycles_required=6 },
        [0x6F] = { .name="???", .operation=op_INVALID, .addr_mode=ADDR_MODE_IMPLIED, .cycles_required=0 },
        [0x70] = { .name="BVS", .operation=op_BVS, .addr_mode=ADDR_MODE_RELATIVE, .cycles_required=2 },
        [0x71] = { .name="ADC", .operation=op_ADC, .addr_mode=ADDR_MODE_INDIRECT_Y, .cycles_required=5 },
        [0x72] = { .name="???", .operation=op_INVALID, .addr_mode=ADDR_MODE_IMPLIED, .cycles_required=0 },
        [0x73] = { .name="???", .operation=op_INVALID, .addr_mode=ADDR_MODE_IMPLIED, .cycles_required=0 },
        [0x74] = { .name="???", .operation=op_INVALID, .addr_mode=ADDR_MODE_IMPLIED, .cycles_required=0 },
        [0x75] = { .name="ADC", .operation=op_ADC, .addr_mode=ADDR_MODE_ZEROPAGE_X, .cycles_required=4 },
        [0x76] = { .name="ROR", .operation=op_ROR, .addr_mode=ADDR_MODE_ZEROPAGE_X, .cycles_required=6 },
        [0x77] = { .name="???", .operation=op_INVALID, .addr_mode=ADDR_MODE_IMPLIED, .cycles_required=0 },
        [0x78] = { .name="SEI", .operation=op_SEI, .addr_mode=ADDR_MODE_IMPLIED, .cycles_required=2 },
        [0x79] = { .name="ADC", .operation=op_ADC, .addr_mode=ADDR_MODE_ABSOLUTE_Y, .cycles_required=4 },
        [0x7A] = { .name="???", .operation=op_INVALID, .addr_mode=ADDR_MODE_IMPLIED, .cycles_required=0 },
        [0x7B] = { .name="???", .operation=op_INVALID, .addr_mode=ADDR_MODE_IMPLIED, .cycles_required=0 },
        [0x7C] = { .name="???", .operation=op_INVALID, .addr_mode=ADDR_MODE_IMPLIED, .cycles_required=0 },
        [0x7D] = { .name="ADC", .operation=op_ADC, .addr_mode=ADDR_MODE_ABSOLUTE_X, .cycles_required=4 },
        [0x7E] = { .name="ROR", .operation=op_ROR, .addr_mode=ADDR_MODE_ABSOLUTE_X, .cycles_required=7 },
        [0x7F] = { .name="???", .operation=op_INVALID, .addr_mode=ADDR_MODE_IMPLIED, .cycles_required=0 },
        [0x80] = { .name="???", .operation=op_INVALID, .addr_mode=ADDR_MODE_IMPLIED, .cycles_required=0 },
        [0x81] = { .name="STA", .operation=op_STA, .addr_mode=ADDR_MODE_INDIRECT_X, .cycles_required=6 },
        [0x82] = { .name="???", .operation=op_INVALID, .addr_mode=ADDR_MODE_IMPLIED, .cycles_required=0 },
        [0x83] = { .name="???", .operation=op_INVALID, .addr_mode=ADDR_MODE_IMPLIED, .cycles_required=0 },
        [0x84] = { .name="STY", .operation=op_STY, .addr_mode=ADDR_MODE_ZEROPAGE, .cycles_required=3 },
        [0x85] = { .name="STA", .operation=op_STA, .addr_mode=ADDR_MODE_ZEROPAGE, .cycles_required=3 },
        [0x86] = { .name="STX", .operation=op_STX, .addr_mode=ADDR_MODE_ZEROPAGE, .cycles_required=3 },
        [0x87] = { .name="???", .operation=op_INVALID, .addr_mode=ADDR_MODE_IMPLIED, .cycles_required=0 },
        [0x88] = { .name="DEY", .operation=op_DEY, .addr_mode=ADDR_MODE_IMPLIED, .cycles_required=2 },
        [0x89] = { .name="???", .operation=op_INVALID, .addr_mode=ADDR_MODE_IMPLIED, .cycles_required=0 },
        [0x8A] = { .name="TXA", .operation=op_TXA, .addr_mode=ADDR_MODE_IMPLIED, .cycles_required=2 },
        [0x8B] = { .name="???", .operation=op_INVALID, .addr_mode=ADDR_MODE_IMPLIED, .cycles_required=0 },
        [0x8C] = { .name="STY", .operation=op_INVALID, .addr_mode=ADDR_MODE_ABSOLUTE, .cycles_required=4 },
        [0x8D] = { .name="STA", .operation=op_STA, .addr_mode=ADDR_MODE_ABSOLUTE, .cycles_required=4 },
        [0x8E] = { .name="STX", .operation=op_INVALID, .addr_mode=ADDR_MODE_ABSOLUTE, .cycles_required=4 },
        [0x8F] = { .name="???", .operation=op_INVALID, .addr_mode=ADDR_MODE_IMPLIED, .cycles_required=0 },
        [0x90] = { .name="BCC", .operation=op_BCC, .addr_mode=ADDR_MODE_RELATIVE, .cycles_required=2 },
        [0x91] = { .name="STA", .operation=op_STA, .addr_mode=ADDR_MODE_INDIRECT_Y, .cycles_required=6 },
        [0x92] = { .name="???", .operation=op_INVALID, .addr_mode=ADDR_MODE_IMPLIED, .cycles_required=0 },
        [0x93] = { .name="???", .operation=op_INVALID, .addr_mode=ADDR_MODE_IMPLIED, .cycles_required=0 },
        [0x94] = { .name="STY", .operation=op_STY, .addr_mode=ADDR_MODE_ZEROPAGE_X, .cycles_required=4 },
        [0x95] = { .name="STA", .operation=op_STA, .addr_mode=ADDR_MODE_ZEROPAGE_X, .cycles_required=4 },
        [0x96] = { .name="STX", .operation=op_STX, .addr_mode=ADDR_MODE_ZEROPAGE_Y, .cycles_required=4 },
        [0x97] = { .name="???", .operation=op_INVALID, .addr_mode=ADDR_MODE_IMPLIED, .cycles_required=0 },
        [0x98] = { .name="TYA", .operation=op_TYA, .addr_mode=ADDR_MODE_IMPLIED, .cycles_required=2 },
        [0x99] = { .name="STA", .operation=op_STA, .addr_mode=ADDR_MODE_ABSOLUTE_Y, .cycles_required=5 },
        [0x9A] = { .name="TXS", .operation=op_TXS, .addr_mode=ADDR_MODE_IMPLIED, .cycles_required=2 },
        [0x9B] = { .name="???", .operation=op_INVALID, .addr_mode=ADDR_MODE_IMPLIED, .cycles_required=0 },
        [0x9C] = { .name="???", .operation=op_INVALID, .addr_mode=ADDR_MODE_IMPLIED, .cycles_required=0 },
        [0x9D] = { .name="STA", .operation=op_STA, .addr_mode=ADDR_MODE_ABSOLUTE_X, .cycles_required=5 },
        [0x9E] = { .name="???", .operation=op_INVALID, .addr_mode=ADDR_MODE_IMPLIED, .cycles_required=0 },
        [0x9F] = { .name="???", .operation=op_INVALID, .addr_mode=ADDR_MODE_IMPLIED, .cycles_required=0 },
        [0xA0] = { .name="LDY", .operation=op_LDY, .addr_mode=ADDR_MODE_IMMEDIATE, .cycles_required=2 },
        [0xA1] = { .name="LDA", .operation=op_LDA, .addr_mode=ADDR_MODE_INDIRECT_X, .cycles_required=6 },
        [0xA2] = { .name="LDX", .operation=op_LDX, .addr_mode=ADDR_MODE_IMMEDIATE, .cycles_required=2 },
        [0xA3] = { .name="???", .operation=op_INVALID, .addr_mode=ADDR_MODE_IMPLIED, .cycles_required=0 },
        [0xA4] = { .name="LDY", .operation=op_LDY, .addr_mode=ADDR_MODE_ZEROPAGE, .cycles_required=3 },
        [0xA5] = { .name="LDA", .operation=op_LDA, .addr_mode=ADDR_MODE_ZEROPAGE, .cycles_required=3 },
        [0xA6] = { .name="LDX", .operation=op_LDX, .addr_mode=ADDR_MODE_ZEROPAGE, .cycles_required=3 },
        [0xA7] = { .name="???", .operation=op_INVALID, .addr_mode=ADDR_MODE_IMPLIED, .cycles_required=0 },
        [0xA8] = { .name="TAY", .operation=op_TAY, .addr_mode=ADDR_MODE_IMPLIED, .cycles_required=2 },
        [0xA9] = { .name="LDA", .operation=op_LDA, .addr_mode=ADDR_MODE_IMMEDIATE, .cycles_required=2 },
        [0xAA] = { .name="TAX", .operation=op_TAX, .addr_mode=ADDR_MODE_IMPLIED, .cycles_required=2 },
        [0xAB] = { .name="???", .operation=op_INVALID, .addr_mode=ADDR_MODE_IMPLIED, .cycles_required=0 },
        [0xAC] = { .name="LDY", .operation=op_LDY, .addr_mode=ADDR_MODE_ABSOLUTE, .cycles_required=4 },
        [0xAD] = { .name="LDA", .operation=op_LDA, .addr_mode=ADDR_MODE_ABSOLUTE, .cycles_required=4 },
        [0xAE] = { .name="LDX", .operation=op_LDX, .addr_mode=ADDR_MODE_ABSOLUTE, .cycles_required=4 },
        [0xAF] = { .name="???", .operation=op_INVALID, .addr_mode=ADDR_MODE_IMPLIED, .cycles_required=0 },
        [0xB0] = { .name="BCS", .operation=op_BCS, .addr_mode=ADDR_MODE_RELATIVE, .cycles_required=2 },
        [0xB1] = { .name="LDA", .operation=op_LDA, .addr_mode=ADDR_MODE_INDIRECT_Y, .cycles_required=5 },
        [0xB2] = { .name="???", .operation=op_INVALID, .addr_mode=ADDR_MODE_IMPLIED, .cycles_required=0 },
        [0xB3] = { .name="???", .operation=op_INVALID, .addr_mode=ADDR_MODE_IMPLIED, .cycles_required=0 },
        [0xB4] = { .name="LDY", .operation=op_LDY, .addr_mode=ADDR_MODE_ZEROPAGE_X, .cycles_required=4 },
        [0xB5] = { .name="LDA", .operation=op_LDA, .addr_mode=ADDR_MODE_ZEROPAGE_X, .cycles_required=4 },
        [0xB6] = { .name="LDX", .operation=op_LDX, .addr_mode=ADDR_MODE_ZEROPAGE_Y, .cycles_required=4 },
        [0xB7] = { .name="???", .operation=op_INVALID, .addr_mode=ADDR_MODE_IMPLIED, .cycles_required=0 },
        [0xB8] = { .name="CLV", .operation=op_CLV, .addr_mode=ADDR_MODE_IMPLIED, .cycles_required=2 },
        [0xB9] = { .name="LDA", .operation=op_LDA, .addr_mode=ADDR_MODE_ABSOLUTE_Y, .cycles_required=4 },
        [0xBA] = { .name="TSX", .operation=op_TSX, .addr_mode=ADDR_MODE_IMPLIED, .cycles_required=2 },
        [0xBB] = { .name="???", .operation=op_INVALID, .addr_mode=ADDR_MODE_IMPLIED, .cycles_required=0 },
        [0xBC] = { .name="LDY", .operation=op_LDY, .addr_mode=ADDR_MODE_ABSOLUTE_X, .cycles_required=4 },
        [0xBD] = { .name="LDA", .operation=op_LDA, .addr_mode=ADDR_MODE_ABSOLUTE_X, .cycles_required=4 },
        [0xBE] = { .name="LDX", .operation=op_LDX, .addr_mode=ADDR_MODE_ABSOLUTE_Y, .cycles_required=4 },
        [0xBF] = { .name="???", .operation=op_INVALID, .addr_mode=ADDR_MODE_IMPLIED, .cycles_required=0 },
        [0xC0] = { .name="CPY", .operation=op_CPY, .addr_mode=ADDR_MODE_IMMEDIATE, .cycles_required=2 },
        [0xC1] = { .name="CMP", .operation=op_CMP, .addr_mode=ADDR_MODE_INDIRECT_X, .cycles_required=6 },
        [0xC2] = { .name="???", .operation=op_INVALID, .addr_mode=ADDR_MODE_IMPLIED, .cycles_required=0 },
        [0xC3] = { .name="???", .operation=op_INVALID, .addr_mode=ADDR_MODE_IMPLIED, .cycles_required=0 },
        [0xC4] = { .name="CPY", .operation=op_CPY, .addr_mode=ADDR_MODE_ZEROPAGE, .cycles_required=3 },
        [0xC5] = { .name="CMP", .operation=op_CMP, .addr_mode=ADDR_MODE_ZEROPAGE, .cycles_required=3 },
        [0xC6] = { .name="DEC", .operation=op_DEC, .addr_mode=ADDR_MODE_ZEROPAGE, .cycles_required=5 },
        [0xC7] = { .name="???", .operation=op_INVALID, .addr_mode=ADDR_MODE_IMPLIED, .cycles_required=0 },
        [0xC8] = { .name="INY", .operation=op_INY, .addr_mode=ADDR_MODE_IMPLIED, .cycles_required=2 },
        [0xC9] = { .name="CMP", .operation=op_CMP, .addr_mode=ADDR_MODE_IMMEDIATE, .cycles_required=2 },
        [0xCA] = { .name="DEX", .operation=op_DEX, .addr_mode=ADDR_MODE_IMPLIED, .cycles_required=2 },
        [0xCB] = { .name="???", .operation=op_INVALID, .addr_mode=ADDR_MODE_IMPLIED, .cycles_required=0 },
        [0xCC] = { .name="CPY", .operation=op_CPY, .addr_mode=ADDR_MODE_ABSOLUTE, .cycles_required=4 },
        [0xCD] = { .name="CMP", .operation=op_CMP, .addr_mode=ADDR_MODE_ABSOLUTE, .cycles_required=4 },
        [0xCE] = { .name="DEC", .operation=op_DEC, .addr_mode=ADDR_MODE_ABSOLUTE, .cycles_required=6 },
        [0xCF] = { .name="???", .operation=op_INVALID, .addr_mode=ADDR_MODE_IMPLIED, .cycles_required=0 },
        [0xD0] = { .name="BNE", .operation=op_BNE, .addr_mode=ADDR_MODE_RELATIVE, .cycles_required=2 },
        [0xD1] = { .name="CMP", .operation=op_CMP, .addr_mode=ADDR_MODE_INDIRECT_Y, .cycles_required=5 },
        [0xD2] = { .name="???", .operation=op_INVALID, .addr_mode=ADDR_MODE_IMPLIED, .cycles_required=0 },
        [0xD3] = { .name="???", .operation=op_INVALID, .addr_mode=ADDR_MODE_IMPLIED, .cycles_required=0 },
        [0xD4] = { .name="???", .operation=op_INVALID, .addr_mode=ADDR_MODE_IMPLIED, .cycles_required=0 },
        [0xD5] = { .name="CMP", .operation=op_CMP, .addr_mode=ADDR_MODE_ZEROPAGE_X, .cycles_required=4 },
        [0xD6] = { .name="DEC", .operation=op_DEC, .addr_mode=ADDR_MODE_ZEROPAGE_X, .cycles_required=6 },
        [0xD7] = { .name="???", .operation=op_INVALID, .addr_mode=ADDR_MODE_IMPLIED, .cycles_required=0 },
        [0xD8] = { .name="CLD", .operation=op_CLD, .addr_mode=ADDR_MODE_IMPLIED, .cycles_required=2 },
        [0xD9] = { .name="CMP", .operation=op_CMP, .addr_mode=ADDR_MODE_ABSOLUTE_Y, .cycles_required=4 },
        [0xDA] = { .name="???", .operation=op_INVALID, .addr_mode=ADDR_MODE_IMPLIED, .cycles_required=0 },
        [0xDB] = { .name="???", .operation=op_INVALID, .addr_mode=ADDR_MODE_IMPLIED, .cycles_required=0 },
        [0xDC] = { .name="???", .operation=op_INVALID, .addr_mode=ADDR_MODE_IMPLIED, .cycles_required=0 },
        [0xDD] = { .name="CMP", .operation=op_CMP, .addr_mode=ADDR_MODE_ABSOLUTE_X, .cycles_required=4 },
        [0xDE] = { .name="DEC", .operation=op_DEC, .addr_mode=ADDR_MODE_ABSOLUTE_X, .cycles_required=7 },
        [0xDF] = { .name="???", .operation=op_INVALID, .addr_mode=ADDR_MODE_IMPLIED, .cycles_required=0 },
        [0xE0] = { .name="CPX", .operation=op_CPX, .addr_mode=ADDR_MODE_IMMEDIATE, .cycles_required=2 },
        [0xE1] = { .name="SBC", .operation=op_SBC, .addr_mode=ADDR_MODE_INDIRECT_X, .cycles_required=6 },
        [0xE2] = { .name="???", .operation=op_INVALID, .addr_mode=ADDR_MODE_IMPLIED, .cycles_required=0 },
        [0xE3] = { .name="???", .operation=op_INVALID, .addr_mode=ADDR_MODE_IMPLIED, .cycles_required=0 },
        [0xE4] = { .name="CPX", .operation=op_CPX, .addr_mode=ADDR_MODE_ZEROPAGE, .cycles_required=3 },
        [0xE5] = { .name="SBC", .operation=op_SBC, .addr_mode=ADDR_MODE_ZEROPAGE, .cycles_required=3 },
        [0xE6] = { .name="INC", .operation=op_INC, .addr_mode=ADDR_MODE_ZEROPAGE, .cycles_required=5 },
        [0xE7] = { .name="???", .operation=op_INVALID, .addr_mode=ADDR_MODE_IMPLIED, .cycles_required=0 },
        [0xE8] = { .name="INX", .operation=op_INX, .addr_mode=ADDR_MODE_IMPLIED, .cycles_required=2 },
        [0xE9] = { .name="SBC", .operation=op_SBC, .addr_mode=ADDR_MODE_IMMEDIATE, .cycles_required=2 },
        [0xEA] = { .name="NOP", .operation=op_NOP, .addr_mode=ADDR_MODE_IMPLIED, .cycles_required=2 },
        [0xEB] = { .name="???", .operation=op_INVALID, .addr_mode=ADDR_MODE_IMPLIED, .cycles_required=0 },
        [0xEC] = { .name="CPX", .operation=op_CPX, .addr_mode=ADDR_MODE_ABSOLUTE, .cycles_required=4 },
        [0xED] = { .name="SBC", .operation=op_SBC, .addr_mode=ADDR_MODE_ABSOLUTE, .cycles_required=4 },
        [0xEE] = { .name="INC", .operation=op_INC, .addr_mode=ADDR_MODE_ABSOLUTE, .cycles_required=6 },
        [0xEF] = { .name="???", .operation=op_INVALID, .addr_mode=ADDR_MODE_IMPLIED, .cycles_required=0 },
        [0xF0] = { .name="BEQ", .operation=op_BEQ, .addr_mode=ADDR_MODE_RELATIVE, .cycles_required=2 },
        [0xF1] = { .name="SBC", .operation=op_SBC, .addr_mode=ADDR_MODE_INDIRECT_Y, .cycles_required=5 },
        [0xF2] = { .name="???", .operation=op_INVALID, .addr_mode=ADDR_MODE_IMPLIED, .cycles_required=0 },
        [0xF3] = { .name="???", .operation=op_INVALID, .addr_mode=ADDR_MODE_IMPLIED, .cycles_required=0 },
        [0xF4] = { .name="???", .operation=op_INVALID, .addr_mode=ADDR_MODE_IMPLIED, .cycles_required=0 },
        [0xF5] = { .name="SBC", .operation=op_SBC, .addr_mode=ADDR_MODE_ZEROPAGE_X, .cycles_required=4 },
        [0xF6] = { .name="INC", .operation=op_INC, .addr_mode=ADDR_MODE_ZEROPAGE_X, .cycles_required=6 },
        [0xF7] = { .name="???", .operation=op_INVALID, .addr_mode=ADDR_MODE_IMPLIED, .cycles_required=0 },
        [0xF8] = { .name="SED", .operation=op_SED, .addr_mode=ADDR_MODE_IMPLIED, .cycles_required=2 },
        [0xF9] = { .name="SBC", .operation=op_SBC, .addr_mode=ADDR_MODE_ABSOLUTE_Y, .cycles_required=4 },
        [0xFA] = { .name="???", .operation=op_INVALID, .addr_mode=ADDR_MODE_IMPLIED, .cycles_required=0 },
        [0xFB] = { .name="???", .operation=op_INVALID, .addr_mode=ADDR_MODE_IMPLIED, .cycles_required=0 },
        [0xFC] = { .name="???", .operation=op_INVALID, .addr_mode=ADDR_MODE_IMPLIED, .cycles_required=0 },
        [0xFD] = { .name="SBC", .operation=op_SBC, .addr_mode=ADDR_MODE_ABSOLUTE_X, .cycles_required=4 },
        [0xFE] = { .name="INC", .operation=op_INC, .addr_mode=ADDR_MODE_ABSOLUTE_X, .cycles_required=7 },
        [0xFF] = { .name="???", .operation=op_INVALID, .addr_mode=ADDR_MODE_IMPLIED, .cycles_required=0 },
};
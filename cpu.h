#include <stdint.h>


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
        uint16_t addr_rel;
        uint8_t  sp;
        uint8_t  acc;
        uint8_t  x;
        uint8_t  y;
        uint8_t status;
        uint8_t data_fetched;
        uint8_t curr_opcode;
        uint8_t cycles_remaining;
};

struct instruction {
        const char *name;
        uint8_t (*operation)(struct cpu *cpu, uint16_t operand_addr);
        enum addr_mode_cpu addr_mode;
        uint8_t cycles_required;
};



// cpu_fetch()?
void cpu_connectbus(struct cpu *cpu, struct bus *bus);
void cpu_tick(struct cpu *cpu);
void cpu_reset(struct cpu *cpu);
void cpu_irq(struct cpu *cpu);
void cpu_nmi(struct cpu *cpu);


// instructions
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

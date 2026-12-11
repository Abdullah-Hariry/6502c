#include <stdint.h>
#include <stdio.h>

#define MAX_MEM (1024 * 64)

uint8_t LDA_IMMEDIATE = 0xA9;
uint8_t LDA_ZERO_PAGE = 0xA5;
// 1 byte == 8 bits (uint8)

struct Mem
{
    unsigned char Data[MAX_MEM];
};

struct CPU
{
    uint16_t PC;
    uint16_t SP;

    uint8_t X, Y;
  
    // registers 
    uint8_t A;
    uint8_t B;
    uint8_t C;
    uint8_t D;
    uint8_t E;
    uint8_t F;
    uint8_t G;
    uint8_t H;
    uint8_t L;
    uint8_t Z;
    uint8_t N;

 
};

void mem_initialise(struct Mem* memory)
{

    for (int i = 0; i < MAX_MEM; i++)
    {
        memory->Data[i] = 0;
    }
};

/* Read address*/
uint8_t mem_read(uint8_t address, struct Mem* memory)
{
    return memory->Data[address];
};


/* Fetches instruction */
uint8_t fetch(struct CPU* cpu, struct Mem* memory, uint8_t cycles)
{
    uint8_t instr = memory->Data[cpu->PC];
    cpu->PC++;
    cycles--;
    return instr;
};

/* read byte */
uint8_t readByte(struct CPU* cpu, struct Mem* memory, uint8_t cycles)
{
    uint8_t instr = memory->Data[cpu->PC];
    cycles--;
    return instr;
};

/* Excutes instruction */
void execute(uint8_t cycles, struct CPU* cpu, struct Mem* memory)
{
    while (cycles > 0)
    {
        uint8_t instr = fetch(cpu, memory, cycles);
        switch (instr)
        {
            case 0xA9: // LDA_IMMEDIATE
                cpu->A = fetch(cpu, memory, cycles);
                cpu->Z = (cpu->A == 0);
                cpu->N = (cpu->A & 0b10000000) > 0;
        
            case 0xA5: // LDA_ZERO_PAGE 
                uint8_t zeroPageAddress = fetch(cpu, memory, cycles);
                cpu->A = readByte(cpu, memory, cycles); 
                cpu->Z = (cpu->A == 0);
                cpu->N = (cpu->A & 0b10000000) > 0;
            break;

            default:
                printf("Instruction not loaded");
                return;
        }     
    }      
}
/* Resets CPU */
void cpu_reset(struct CPU* cpu)
{
        cpu->PC = 0x00FF;
        cpu->SP = 0x0000;       
        /* reset registers */
        // Reset flags
        cpu->D = cpu->E = cpu->F = cpu->G =cpu->H =cpu->L = 0;
        cpu->A = cpu->X = cpu->Y = 0;
};

int main()
{
    struct Mem memory;
    struct CPU cpu;
    cpu_reset(&cpu);
    // mem_initialise(&memory);
    // start - tiny program
    memory.Data[0] = 0xA9; // Note this works only when PC is set to zero instead of 255
    execute(2, &cpu, &memory);
    return 0;
};
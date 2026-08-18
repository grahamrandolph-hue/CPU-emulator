#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>

struct CPU {
	uint8_t registers[4];
	uint8_t memory[256];
	uint8_t pc;
	bool halted;
};

uint8_t instructions[] = {
	0x02, 0x00, 0x00,
	0x02, 0x01, 0x01,
	0x02, 0x03, 0x00,
	0x04, 0x00, 0x01, 
	0x04, 0x01, 0x00,  
	0x06, 0x03, 0x06,
	0x07
};

void doInstruction(struct CPU *cpu) {
	switch (instructions[cpu->pc]) {
		case 0x01: // load [destination register] [memory address]
			cpu->registers[instructions[cpu->pc + 1]] = cpu->memory[instructions[cpu->pc + 2]];
			//printf("%x\n", cpu->memory[instructions[cpu->pc + 2]]);
			cpu->pc += 3;

			printf("case 1\n");
			break;
		case 0x02: // load [destination register] [value]
			cpu->registers[instructions[cpu->pc + 1]] = instructions[cpu->pc + 2];
			//printf("%x\n", instructions[cpu->pc + 0]);
			cpu->pc += 3;
			//printf("case 2\n");
			break;
		case 0x03: // store [register] [memory address]
			cpu->memory[instructions[cpu->pc + 2]] = cpu->registers[instructions[cpu->pc + 1]];
			//printf("%x\n", cpu->registers[instructions[cpu->pc + 1]]);
			cpu->pc += 3;

			printf("case 3\n");
			break;
		case 0x04: // add [destination / source 1] [source 2]
			cpu->registers[instructions[cpu->pc + 1]] = cpu->registers[instructions[cpu->pc + 1]] + cpu->registers[instructions[cpu->pc + 2]];
			cpu->pc += 3;			

			//printf("case 4\n");
			break;
		case 0x05: // subtract [destination / source 1] [source 2]
			cpu->registers[instructions[cpu->pc + 1]] = cpu->registers[instructions[cpu->pc + 1]] - cpu->registers[instructions[cpu->pc + 2]];
			cpu->pc += 3;	

			printf("case 5\n");
			break;
		case 0x06: // jump if zero [register] [target address]
			if (cpu->registers[instructions[cpu->pc + 1]] == 0) {
				cpu->pc = instructions[cpu->pc + 2];
			} else {
				cpu->pc += 3;
			}

			//printf("case 6\n");
			break;
		case 0x07: // halt
			cpu->halted = true;
			cpu->pc++;

			printf("case 7\n");
			printf("//////Program Halted////// \nRegisters: \n%02x\n%02x\n%02x\n%02x\n", cpu->registers[0], cpu->registers[1], cpu->registers[2], cpu->registers[3]);

			break;
		default:
			printf("bad opcode\n");
			break;
	}
}

void initiateCPU(struct CPU *cpu) {
	cpu->registers[0] = 0x00;
	cpu->registers[1] = 0x00;
	cpu->registers[2] = 0x00;
	cpu->registers[3] = 0x00;

	for(int i = 0; i < 256; i ++) {
		cpu->memory[i] = 0x00;
	}

	cpu->pc = 0x00;
	cpu->halted = false;
}

int main() {
	struct CPU cpu1;
	initiateCPU(&cpu1);

	while (!cpu1.halted) {
		doInstruction(&cpu1);

	}


	return 0;
}

//
// Created by hanqi on 25-7-29.
//

#ifndef LEG_ASSEMBLER_ASSEMBLER_H
#define LEG_ASSEMBLER_ASSEMBLER_H
#include "Assembler.h"
#include "Assembler.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>

int asm_file();
int asm_file_o();
void read();
uint32_t Compile_HEX();
FILE* output_hex_file();




typedef struct Instruction
{
    unsigned char op;
    unsigned char data_1;
    unsigned char data_2;
    unsigned char arg;
} machine_code;

typedef struct asm_instruction {
    char* instruction; // 指令
    unsigned char machine_code; // 对应机器码
    unsigned char code_x; // 代码x部分
} asm_instruction;

typedef struct asm_Additional {
    char *instruction; // 指令
    unsigned char machine_code;
}asm_Additional;

#endif
//
// Created by hanqi on 25-7-29.
// Country: China 作者:韩琦 拼音:hanqi
// English name:Erick
//图灵完备LEG的汇编器
//在图灵完备的游戏当中，突发奇想想用FPGA实现LEG计算机架构
// 但是手动机器码太麻烦了，所以我像弄一个简单的汇编器，来方便编程
#include <stdio.h>
#include "Assembler.h"

int main(void) {
    FILE *file= fopen("F:\\project\\computer\\c\\LEG_Assembler\\OUTPUT\\main.hex", "w");
    printf("hello word!\n");
    output_hex_file("F:\\project\\computer\\c\\LEG_Assembler\\OUTPUT\\main.hex");
    asm_file();
    Compile_HEX(file);
    return 0;
}

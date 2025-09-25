//
// Created by hanqi on 25-7-29.
//

#include "Assembler.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
asm_Additional asm_Additional_leg[] = {
        {"IMMx",0xC0},
        {"IMM1",0x80},
        {"IMM2",0x40},
        {'\0',0x00},
};

asm_instruction asm_leg[] = {
        {"ADDii", 0xC0, 4},
        {"SUBii", 0xC1, 4},
        {"END", 0xE0, 2},
        {"ADD", 0x00, 4},
        {"SUB", 0x01, 4},
        {"ADDix", 0x80, 4},
        {"SUBix", 0x81, 4},
        {"ADDxi", 0x40, 4},
        {"SUBxi", 0x41, 4},
        {"REG_DELAY",0xc8,2},
        {"MOV",0x40,3},
        {"AND",0x02,4},
        {"ANDii",0xC2,4},
        {"ANDxi",0x42,4},
        {"ANDix",0x82,4},
        {"OR",0x03,4},
        {"ORii",0xC3,4},
        {"ORxi",0x43,4},
        {"ORix",0x83,4},
        {"NOT",0x04,4},
        {"NOTii",0xC4,4},
        {"NOTxi",0x44,4},
        {"NOTix",0x84,4},
        {"XOR",0x05,4},
        {"XORii",0xC5,4},
        {"XORxi",0x45,4},
        {"XORix",0x85,4},
        {"MUL",0x06,4},
        {"MULii",0xC6,4},
        {"MULxi",0x46,4},
        {"MULix",0x86,4},
        {"DIV",0x07,4},
        {"DIVii",0xC7,4},
        {"DIVxi",0x47,4},
        {"DIVix",0x87,4},
        {"MOD",0x10,4},
        {"MODii",0xD0,4},
        {"MODxi",0x50,4},
        {"MODix",0x90,4},

        {"IF_EQUAL",0x20,4},
        {"IF_NOT_EQUAL",0x21,4},
        {"IF_LESS",0x22,4},
        {"IF_LESS_EQUAL",0x23,4},
        {"IF_GREATER",0x24,4},
        {"IF_GREATER_EQUAL",0x25,4},
        {"IFDELAY",0x26,2},
        {"SHL",0x11,4},
        {"SHLii",0xD1,4},
        {"SHLxi",0x51,4},
        {"SHLix",0x91,4},
        {"SHR",0x12,4},
        {"SHRii",0xD2,4},
        {"SHRxi",0x52,4},
        {"SHRix",0x92,4},

        //{"MUL", 0x02, 4},
        // 添加更多的指令...
};

int char_pit=0;
char asm_path;
FILE *fp = NULL;
char buff[255];
char op_char[50];
char ad_op[50];
int asm_Additional_machine=0;

int asm_file()
{
    printf("请输入汇编文件地址：");
    scanf("%s", &asm_path);

    // Check if the file has an ".asm" extension
    if (strstr(&asm_path, ".asm") == NULL) {
        printf("ERROR:输入的文件不是汇编文件。\n");
        return -1; // Return an error code
    }

    fp = fopen(&asm_path, "r");
    if (fp == NULL) {
        printf("无法打开文件\n");
        return -1; // 或者其他适当的错误处理
    }
    return 0;
}

int Additional_instructions(){
    int i=0;
    int id=0;
    while(op_char[i]!=' '){
        if(op_char[i]=='|'){
            id=1;
            op_char[i]='\0';
            int y=0;
            i++;
            while (op_char[i]!='\0'){
                ad_op[y]=op_char[i];
                y++;
                i++;
            }
            ad_op[y]='\0';
            printf("指令扩展：%s,%s\n",op_char,ad_op);
            break;
        }
        asm_Additional_machine=0;
        i++;
    }
    if(id!=1){
        return 0;
        ad_op[0]='\0';
    }


    int num_instructions = sizeof(asm_Additional_leg) / sizeof(asm_Additional_leg[0]);
    for (int c=0;c<=num_instructions-1;c++){
        if(strcmp(ad_op,asm_Additional_leg[c].instruction)==0) {
            asm_Additional_machine = asm_Additional_leg[c].machine_code;
            break;
        }
    }

}

int asm_file_o()
{
    fp = fopen("F:\\project\\computer\\c\\LEG_Assembler\\main.asm", "r");
    if (fp == NULL) {
        printf("无法打开文件\n");
        return -1; // 或者其他适当的错误处理
    }
    return 0;
}

void read(){

    fgets(buff, sizeof(buff), fp);
    if (buff != NULL) {
        printf("读取到的内容: %s", buff);
        int op_char_pit=0;
        while (buff[char_pit-1]!=' '){
            op_char[op_char_pit] = buff[char_pit];
            char_pit++;
            op_char_pit++;
        }
        //char_pit++;
        op_char[op_char_pit-1]= '\0';
        printf("汇编切片:OP:%s  ",op_char);

    } else {
        printf("无法读取文件内容\n");
    }
}

/**
 * 从缓冲区中提取地址数据
 * @return 返回提取到的整型地址数据
 */
int address(){
    int data;              // 用于存储最终转换后的整型数据
    char data_x[50];       // 用于临时存储从缓冲区提取的字符数据
    int data1_char_pit=0;  // 用于记录当前提取字符的位置索引
    // 循环提取缓冲区中的字符，直到遇到空格或换行符
    while ((buff[char_pit]!=' ') && (buff[char_pit]!='\n')){
        data_x[data1_char_pit] = buff[char_pit];  // 将缓冲区字符存入临时数组
        char_pit++;        // 移动到缓冲区下一个位置
        data1_char_pit++;  // 增加临时数组的位置索引
    }
    char_pit++;           // 跳过空格或换行符
    data_x[data1_char_pit]= '\0';  // 在临时数组末尾添加字符串结束符
    // 注释掉的代码：用于调试输出提取的数据（十六进制格式）
    //printf("DATA_1:%02x ",atoi(data_x));
    data=atoi(data_x);    // 将字符数组转换为整型数据
    return data;          // 返回转换后的整型地址数据
}

void split_24bit_to_3x8bit(uint32_t data, uint8_t *byte1, uint8_t *byte2, uint8_t *byte3) {
    // 提取最高8位（第24-31位）
    *byte1 = (uint8_t)((data >> 16) & 0xFF);

    // 提取中间8位（第16-23位）
    *byte2 = (uint8_t)((data >> 8) & 0xFF);

    // 提取最低8位（第0-7位）
    *byte3 = (uint8_t)(data & 0xFF);
}

uint32_t Compile_HEX(FILE *hex_file){
    while (1){
        machine_code machine_leg;
        int num_instructions = sizeof(asm_leg) / sizeof(asm_leg[0]);
        read();

        Additional_instructions();

        if(strcmp(op_char, "END_PROGRAME")==0){
            fclose(hex_file);
            return 0;
        }
        for (int i=0;i<=num_instructions-1;i++)
        {
            if(strcmp(op_char, asm_leg[i].instruction) == 0)
            {

                machine_leg.op=asm_leg[i].machine_code+asm_Additional_machine;
                if(asm_leg[i].code_x==4){
                    machine_leg.data_1=address();
                    machine_leg.data_2=address();
                    machine_leg.arg=address();
                    printf("DATA_1:%02x DATA_2:%d arg:%d\n",machine_leg.data_1,machine_leg.data_2,machine_leg.arg);
                    break;
                }else if(asm_leg[i].code_x==2){
                    if(strcmp(asm_leg[i].instruction,"REG_DELAY")==0){
                        split_24bit_to_3x8bit(address(),&machine_leg.data_1,&machine_leg.data_2,&machine_leg.arg);
                        break;
                    }else if(strcmp(asm_leg[i].instruction,"END")==0 || strcmp(asm_leg[i].instruction,"IFDELAY")==0){
                        machine_leg.data_1 = 0x00;
                        machine_leg.data_2 = 0x00;
                        machine_leg.arg = address();
                        break;
                    }
                }else if(asm_leg[i].code_x==3){
                    machine_leg.data_1=address();
                    machine_leg.data_2=0x00;
                    machine_leg.arg=address();
                    printf("DATA_1:%02x DATA_2:%d arg:%d\n",machine_leg.data_1,machine_leg.data_2,machine_leg.arg);
                    break;
                }
            }
        }

        printf("指令分部编译HEX:%02x %02x %02x %02x\n",machine_leg.op,machine_leg.data_1,machine_leg.data_2,machine_leg.arg);
        uint32_t machine_HEX = 0;
        machine_HEX |= (machine_leg.op << 24);
        machine_HEX |= (machine_leg.data_1 << 16);
        machine_HEX |= (machine_leg.data_2 << 8);
        machine_HEX |= machine_leg.arg;
        printf("指令整合编译HEX:%08x\n",machine_HEX);
        fprintf(hex_file, "%08X\n", machine_HEX);
        char_pit=0;
        asm_Additional_machine=0;
    }
    //fclose("F:\project\computer\c\LEG_Assembler\OUTPUT\main.hex");
}

FILE* output_hex_file(const char* filename) {
    FILE *hex_file = fopen(filename, "w");
    if (hex_file == NULL) {
        printf("无法创建HEX文件\n");
        return NULL;
    }
    return hex_file;
}


#include <stdio.h>
#include "../include/copy_engine.h"

int copy_by_std_io(const char *src_path, const char *dest_path){
    FILE *src_fp, *dest_fp;
    int ch;// 注意：fgetc 返回的是 int，用来接收 EOF

// 1. 打开源文件
    src_fp = fopen(src_path,"r");
    if(src_fp == NULL){
       perror("Std_IO:Fopen source file failed");
       return -1;
    }

// 2. 打开目标文件
    dest_fp = fopen(dest_path,"w");
    if(dest_fp == NULL){
       perror("Std_IO:Fopen dest file failed");
       fclose(src_fp);
       return -1;
    }

// 3. 循环读写（每次利用 fgetc/fputc 操作 1 字节）
    while((ch = fgetc(src_fp)) != EOF) {
        if(fputc(ch,dest_fp) == EOF){
           perror("Std_IO:Fputc error");
           fclose(src_fp);
           fclose(dest_fp);
           return -1;
           }
    }
// 4. 关闭文件流
    fclose(src_fp);
    fclose(dest_fp);
    return 0;
}


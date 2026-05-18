#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdio.h>
#include "../include/copy_engine.h"

int copy_by_sys_io(const char *src_path,const char *dest_path){
    int src_fd,dest_fd;
    char ch;
    ssize_t read_bytes;

// 1. 打开源文件（只读）
    src_fd = open(src_path, O_RDONLY);
    if (src_fd < 0){
        perror("Sys_IO:Open source file faild");
        return -1;
    }

// 2. 创建并打开目标文件（只写、不存在则创建、存在则清空，权限 0664）
    dest_fd = open(dest_path, O_WRONLY | O_CREAT | O_TRUNC,0664);
    if(dest_fd < 0){
       perror("Sys_IO:Open dest file failed");
       close(src_fd);
       return -1;
    }

// 3. 循环读写（每次只搬运 1 字节）
    while ((read_bytes = read(src_fd,&ch,1)) > 0){
        if (write(dest_fd,&ch,1) != 1) {
            perror("Sys_IO:Write error");
            close(src_fd);
            close(dest_fd);
            return -1;
        }
     }

// 4. 关闭文件描述符，释放钥匙
    close(src_fd);
    close(dest_fd);
    return 0;
}

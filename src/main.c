#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/copy_engine.h"

int main(int argc, char *argv[]) {
    // 单文件：./my_file_tool <sys|std> <src_file> <dest_file>
    // 目录复制：./my_file_tool -r <src_dir> <dest_dir> [filter]
    if (argc < 4 || argc > 5) {
        printf("Usage:\n");
        printf("  File Copy: %s <sys|std> <source_file> <dest_file>\n", argv[0]);
        printf("  Dir  Copy: %s -r <source_dir> <dest_dir> [regex_filter]\n", argv[0]);
        return -1;
    }

    int ret = -1;
    char *filter = (argc == 5) ? argv[4] : ""; // 获取可选的正则规则

    if (strcmp(argv[1], "-r") == 0) {
        printf("Starting recursive directory copy with filter [%s]...\n", filter);
        write_log("START", "Directory copy process initiated.");
        ret = copy_directory(argv[2], argv[3], filter);
    } else if (strcmp(argv[1], "sys") == 0) {
        printf("Starting file copy using System I/O...\n");
        ret = copy_by_sys_io(argv[2], argv[3]);
    } else if (strcmp(argv[1], "std") == 0) {
        printf("Starting file copy using Standard I/O...\n");
        ret = copy_by_std_io(argv[2], argv[3]);
    } else {
        printf("Unknown option! Use 'sys', 'std', or '-r'.\n");
        return -1;
    }

    if (ret == 0) {
        printf("\n>>> All operations completed successfully! <<<\n");
        if (strcmp(argv[1], "-r") == 0) write_log("END", "Directory copy completed successfully.");
    } else {
        printf("\n>>> Operation failed! <<<\n");
        if (strcmp(argv[1], "-r") == 0) write_log("END", "Directory copy aborted due to errors.");
    }

    return ret;
}

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <dirent.h>
#include <unistd.h>
#include <regex.h>
#include <time.h>
#include "../include/copy_engine.h"

// 统一日志写入实现（标准 I/O 二：格式化输出到文件）
void write_log(const char *status, const char *msg) {
    FILE *log_fp = fopen("my_file_tool.log", "a"); // "a" 为追加模式，保留历史日志
    if (log_fp == NULL) return;

    time_t rawtime;
    struct tm *timeinfo;
    char time_str[64];

    // 获取并格式化当前系统时间
    time(&rawtime);
    timeinfo = localtime(&rawtime);
    strftime(time_str, sizeof(time_str), "%Y-%m-%d %H:%M:%S", timeinfo);

    // 格式化输出到日志文件
    fprintf(log_fp, "[%s] [%s] %s\n", time_str, status, msg);
    fclose(log_fp);
}

int copy_directory(const char *src_dir, const char *dest_dir, const char *filter) {
    DIR *dp;
    struct dirent *entry;
    char src_path[1024];
    char dest_path[1024];
    char log_buf[2048];
    regex_t reg;
    int has_filter = (filter != NULL && strlen(filter) > 0);

    // 1. 如果有过滤规则，提前编译正则表达式（呼应正则表达式课件 P4）
    if (has_filter) {
        if (regcomp(&reg, filter, REG_EXTENDED | REG_NOSUB) != 0) {
            perror("Regex: Compile failed");
            return -1;
        }
    }

    // 2. 创建目标目录
    mkdir(dest_dir, 0775);

    // 3. 打开源目录
    dp = opendir(src_dir);
    if (dp == NULL) {
        snprintf(log_buf, sizeof(log_buf), "Failed to open directory: %s", src_dir);
        write_log("ERROR", log_buf);
        if (has_filter) regfree(&reg);
        return -1;
    }

    // 4. 遍历目录
    while ((entry = readdir(dp)) != NULL) {
        // 过滤 "." 和 ".."
        if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0) {
            continue;
        }

        snprintf(src_path, sizeof(src_path), "%s/%s", src_dir, entry->d_name);
        snprintf(dest_path, sizeof(dest_path), "%s/%s", dest_dir, entry->d_name);

        if (entry->d_type == DT_DIR) {
            // 遇到子目录，直接递归
            copy_directory(src_path, dest_path, filter);
        } 
        else if (entry->d_type == DT_REG) {
            // 遇到普通文件，检查是否满足正则过滤器
            if (has_filter) {
                // 用编译好的正则去匹配文件名 entry->d_name（呼应正则表达式课件 P5）
                if (regexec(&reg, entry->d_name, 0, NULL, 0) != 0) {
                    // 匹配失败，说明被过滤掉了
                    snprintf(log_buf, sizeof(log_buf), "Filtered out file: %s", src_path);
                    write_log("SKIP", log_buf);
                    continue; 
                }
            }

            // 执行复制
            printf("Copying: %s -> %s\n", src_path, dest_path);
            if (copy_by_std_io(src_path, dest_path) == 0) {
                snprintf(log_buf, sizeof(log_buf), "Copied %s to %s", src_path, dest_path);
                write_log("SUCCESS", log_buf);
            } else {
                snprintf(log_buf, sizeof(log_buf), "Failed to copy %s", src_path);
                write_log("FAIL", log_buf);
            }
        }
    }

    closedir(dp);
    if (has_filter) regfree(&reg); // 释放正则内存（好习惯！）
    return 0;
}

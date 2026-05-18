#ifndef _COPY_ENGINE_H_
#define _COPY_ENGINE_H_

// 阶段一：单文件复制核心
int copy_by_sys_io(const char *src_path, const char *dest_path);
int copy_by_std_io(const char *src_path, const char *dest_path);

// 阶段二、三：带正则过滤的递归目录复制（filter 为正则规则字符串，如 "\.txt$"）
int copy_directory(const char *src_dir, const char *dest_dir, const char *filter);

// 统一的日志记录函数
void write_log(const char *status, const char *msg);

#endif

# 定义变量
CC := gcc
CFLAGS := -Wall -g -I./include
TARGET := my_file_tool
SRCS := src/main.c src/sys_io_engine.c src/std_io_engine.c src/dir_engine.c
OBJS := $(SRCS:.c=.o)

# 默认目标
all: $(TARGET)

# 生成最终可执行文件
$(TARGET): $(OBJS)
	$(CC) $(OBJS) -o $(TARGET)

# 模式规则生成 .o 文件
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# 清理垃圾
clean:
	rm -f src/*.o $(TARGET)

.PHONY: all clean

# Smart Embedded Linux Data Management & Asynchronous Log Engine (my_file_tool)

## 📌 项目简介 (Project Overview)
本项目是一款针对嵌入式 Linux 边缘计算设备（如工业智能网关、车载车载 T-Box、机器人控制器）在恶劣环境下对高频传感器数据进行**高效过滤、高性能备份、多层漫游及黑匣子日志追溯**需求而设计的工业级文件系统数据管理引擎。

项目基于 Linux 应用层核心 API、C 标准 I/O 流控制机制以及 POSIX 正则表达式状态机，通过模块化解耦架构实现。深度对比了底层内核态系统调用与用户空间缓冲区的性能差异，具备生产环境下的内存防爆与高内聚特性。

## 🛠️ 技术栈 (Tech Stack)
* **核心语言**：标准 C 语言 (C99 / GNU99)
* **操作系统**：Linux (Ubuntu 宿主机 / ARM 仿真虚拟平台)
* **应用层 API**：Linux 系统调用 (`open`, `read`, `write`, `close`)、ANSI C 标准 I/O (`fopen`, `fgetc`, `fputc`, `fclose`)
* **文件系统漫游**：POSIX 目录流 API (`opendir`, `readdir`, `closedir`, `mkdir`)
* **流匹配引擎**：POSIX 正则表达式状态机 (`<regex.h>`: `regcomp`, `regexec`)
* **构建系统**：高度参数化自动化构建工具 (`Makefile`)

## ✨ 核心特性 (Key Features)
1. **多级双 I/O 驱动架构**：
   * **System I/O 内核内核态切换模式**：直接调用系统调用，透传内核。
   * **Standard I/O 流式缓冲区模式**：利用 `glibc` 维护的用户空间缓冲区，在海量小文件或块操作中大幅降低进程跨越“用户态-内核态”的 CPU 软中断频率。
2. **安全目录漫游与栈防爆机制**：
   采用多层递归漫游算法深入嵌套文件系统内部，设计了严格的边界指针过滤矩阵，从底层完全屏蔽 `.`（当前目录）和 `..`（父目录）幽灵路径，防止在有限进程栈空间下引发的无限死循环与栈溢出崩溃。
3. **内存级状态机正则过滤**：
   将过滤逻辑下沉至目录流遍历链，在内存中动态通过正则表达式（元字符限定、字符组匹配）对文件名进行高精阻击，仅放行特定后缀（如 `.log`）或特定编码的结构体数据文件，规避无效磁盘 I/O。
4. **嵌入式黑匣子规范化日志追溯**：
   基于标准 I/O 格式化控制（`snprintf`/`fprintf`），在无屏幕运行环境下独立维护后台追加型系统日志 `my_file_tool.log`。内置 5 大原子级状态码映射（`START` / `SKIP` / `SUCCESS` / `FAIL` / `END`）并嵌入高精度系统时间戳。

## 📂 源码模块说明 (Module Architecture)
* `include/copy_engine.h`：统一接口定义与外部日志函数声明。
* `src/sys_io_engine.c`：系统调用级裸 I/O 读写内核实现。
* `src/std_io_engine.c`：C 标准库级带缓冲流式读写内核实现。
* `src/dir_engine.c`：深度优先递归遍历算法、正则匹配器与格式化日志记录器实现。
* `src/main.c`：多参数命令行交互控制台与分流核心。

## ⚡ 快速开始 (Quick Start)

### 1. 编译构建
在项目根目录下通过 `Makefile` 进行一键自动化动态编译：
```bash
make

# 软件与系统安全实验 2A：栈溢出与 ROP

本仓库收录实验 2A 的七个本地教学靶场及对应利用脚本，用于观察栈溢出如何改变控制流，以及不同 ROP 方法如何复用程序代码完成验证。

## 实验内容

| 实验 | 架构 | 利用思路 | 验证结果 |
| --- | --- | --- | --- |
| `ret2text32` | IA-32 | 覆盖返回地址，跳转到程序已有函数 | `RET2TEXT_OK` |
| `ret2shellcode32` | IA-32 | 返回到靶场显式建立的 RWX 映射并执行 shellcode | `RET2SHELLCODE_OK` |
| `ret2syscall32` | IA-32 | 设置寄存器并用 `int 0x80` 调用 `execve` | `RET2SYSCALL_OK` |
| `ret2libc1_32` | IA-32 | 使用 `system@plt` 和目标内的 `/bin/sh` 字符串 | `RET2LIBC1_OK` |
| `ret2libc2_32` | IA-32 | 先把字符串写入 BSS，再调用 `system@plt` | `RET2LIBC2_OK` |
| `ret2csu64` | x86-64 | 复用 CSU 风格 gadget 设置参数并间接调用 `write` | `CTFWIKI_RET2CSU_OK` |
| `ret2srop64` | x86-64 | 伪造信号帧触发 `rt_sigreturn`，恢复寄存器后调用 `write` | `CTFWIKI_SROP_OK` |

这些靶场是为课程实验编写的本地示例，不是 CTF-Wiki 或赛事题目提供的原始 ELF，也不连接远程服务。SROP 示例只输出固定标记，不启动 shell。

## 环境准备

建议使用 Ubuntu 24.04 或 Ubuntu WSL2。需要支持 32 位目标编译的 GCC、GNU binutils 和 Python 3。利用脚本只使用 Python 标准库。

在 Ubuntu/Debian 上可安装编译依赖：

```bash
sudo apt update
sudo apt install build-essential gcc-multilib libc6-dev-i386 binutils python3
```

## 编译与运行

在仓库目录中编译七个靶场，再运行全部演示：

```bash
bash build.sh
python3 demo_all.py
```

也可以单独运行一个实验，例如：

```bash
python3 exp_ret2text32.py
python3 exp_ret2csu64.py
python3 exp_ret2srop64.py
```

`build.sh` 将本地二进制写入 `build/`。若 32 位目标编译失败，请先确认 GCC multilib 和 i386 开发库已安装。每个脚本会检查目标输出和退出状态，并在成功时打印对应的 `[PASS]` 行。

## SROP 实验说明

`ret2srop64.c` 提供两阶段输入：第一阶段将控制流转到 `stage_read`，第二阶段精确读取 15 字节，使 `read` 返回值成为 x86-64 的 `rt_sigreturn` 系统调用号。`exp_ret2srop64.py` 构造 248 字节信号帧，恢复 `write(1, "CTFWIKI_SROP_OK\n", 16)` 所需的寄存器和段选择子。写出标记后，靶场通过直接的 `SYS_exit(0)` 系统调用正常退出。

在 Ubuntu WSL 的一次实机运行中，脚本显示了 `CTFWIKI_SROP_OK`，并输出：

```text
[PASS] ret2srop: observed CTFWIKI_SROP_OK (exit=0)
```

## 文件结构

- `ret2*.c`：本地教学目标程序。
- `exp_*.py`：构造输入、运行对应目标并检查验证标记的脚本。
- `common.py`：符号读取、输入打包和结果检查等共享函数。
- `build.sh`：编译全部七个目标。
- `demo_all.py`：依次运行全部七个利用脚本。

> 这些程序故意包含栈溢出和特定的内存保护配置，仅用于隔离的本地课程实验。请勿将靶场部署为网络服务或用于未授权目标。

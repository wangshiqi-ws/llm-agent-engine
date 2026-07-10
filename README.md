# LLM Agent Engine (C++17)

一个轻量级的 LLM Agent 推理与执行引擎，基于 C++17 实现 ReAct 模式，集成 llama-cpp-python 作为推理后端，并内置基于 Linux seccomp 的系统调用沙箱。

## 核心特性

- ReAct Agent 状态机：使用 std::variant 和 std::visit 实现类型安全的思考->行动->观察循环
- 进程隔离沙箱：基于 fork() + seccomp 实现系统调用过滤
- 跨语言推理后端：通过 Python 进程调用 llama-cpp-python
- 轻量级 KV Cache 池：单例管理多会话缓存

## 快速开始

### 环境要求
- Ubuntu 22.04 / WSL2
- CMake 3.18+, GCC/G++ 11+
- Python 3.10+
- libseccomp-dev

### 编译与运行
```bash
sudo apt install cmake g++ libseccomp-dev
python3 -m venv venv
source venv/bin/activate
pip install llama-cpp-python
mkdir build && cd build
cmake .. && make -j$(nproc)
./llm_agent
```

## 项目架构

- src/main.cpp - 主入口
- src/inference/ - 推理引擎
- src/agent/ - ReAct 状态机
- src/sandbox/ - seccomp 沙箱

---
Built for C++ Backend Interview Demo.

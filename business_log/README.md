# 多业务日志系统

基于 spdlog 的多业务日志管理系统，支持根据业务类型将日志写入不同的文件。

## 功能特性

1. **多业务分离**：支持 4 种业务类型（屏幕录制、桌面操作、键盘录制、声音录制），每种业务有独立的日志文件
2. **自动轮转**：每个业务日志最多保留 3 个文件，单个文件最大 30MB
3. **线程安全**：支持多线程并发写入
4. **简单易用**：通过业务类型枚举标识写入对应日志文件
5. **可配置**：支持自定义日志目录、文件大小、保留数量、日志级别等

## 文件说明

| 文件 | 说明 |
|------|------|
| `business_log_single.h` | **单文件版本**（推荐），包含所有实现，直接包含即可使用 |
| `business_log_manager.h` | 头文件（分离版本） |
| `business_log_manager.cpp` | 实现文件（分离版本） |
| `simple_example.cpp` | 简单使用示例 |
| `example.cpp` | 完整功能示例 |
| `CMakeLists.txt` | CMake 构建配置 |

## 快速开始

### 方法一：单文件版本（推荐）

只需包含 `business_log_single.h` 即可：

```cpp
#include "business_log_single.h"
#include <iostream>

using namespace business_log;

int main() {
    // 初始化（可选）
    Config config;
    config.log_dir = "logs";              // 日志目录
    config.max_file_size = 30 * 1024 * 1024;  // 30MB
    config.max_files = 3;                 // 保留3个文件
    config.enable_console = true;         // 同时输出到控制台
    init(config);

    // 写入不同业务的日志
    info(BusinessType::Screen, "开始录制屏幕");
    debug(BusinessType::Screen, "分辨率: 1920x1080");
    
    info(BusinessType::Desktop, "打开桌面");
    warn(BusinessType::Desktop, "窗口最小化");
    
    info(BusinessType::Keyboard, "开始监听键盘");
    info(BusinessType::Audio, "开始录制音频");
    error(BusinessType::Audio, "音频设备错误");

    // 关闭日志系统
    shutdown();
    return 0;
}
```

### 方法二：分离版本

包含头文件和实现文件：

```cpp
#include "business_log_manager.h"

// 编译时需要同时编译 business_log_manager.cpp
```

## API 说明

### 业务类型枚举

```cpp
enum class BusinessType {
    Screen,     // 录制屏幕
    Desktop,    // 打开桌面
    Keyboard,   // 录制键盘
    Audio       // 录制声音
};
```

### 配置结构体

```cpp
struct Config {
    std::string log_dir = "logs";           // 日志目录
    size_t max_file_size = 30 * 1024 * 1024; // 单个文件最大30MB
    size_t max_files = 3;                    // 最多保留3个文件
    bool enable_console = false;             // 是否同时输出到控制台
    spdlog::level::level_enum level = spdlog::level::info; // 日志级别
};
```

### 全局函数

```cpp
// 初始化日志系统
void init(const Config& config = Config{});

// 写入日志
void log(BusinessType type, spdlog::level::level_enum level, const std::string& message);
void info(BusinessType type, const std::string& message);
void warn(BusinessType type, const std::string& message);
void error(BusinessType type, const std::string& message);
void debug(BusinessType type, const std::string& message);

// 刷新所有日志
void flush();

// 关闭日志系统
void shutdown();
```

### 类方法风格

```cpp
auto& manager = BusinessLogManager::instance();
manager.init(config);
manager.info(BusinessType::Screen, "消息");
manager.flush_all();
manager.shutdown();
```

## 日志文件结构

执行后会生成以下日志文件：

```
logs/
├── Screen.log      # 当前屏幕录制日志
├── Screen.1.log    # 历史屏幕录制日志
├── Screen.2.log    # 历史屏幕录制日志
├── Desktop.log     # 当前桌面操作日志
├── Desktop.1.log   # 历史桌面操作日志
├── Keyboard.log    # 当前键盘录制日志
└── Audio.log       # 当前声音录制日志
```

## 日志格式示例

```
[2024-01-15 10:30:25.123] [Screen] [info] 开始录制屏幕
[2024-01-15 10:30:25.456] [Screen] [debug] 分辨率: 1920x1080
[2024-01-15 10:30:30.789] [Audio] [error] 音频设备初始化失败
```

## 编译说明

### 使用 CMake

```bash
cd business_log
mkdir build && cd build
cmake ..
make
```

### 手动编译（单文件版本）

```bash
# Linux/macOS
g++ -std=c++17 -I../include simple_example.cpp -o simple_example -lpthread

# Windows (Visual Studio)
cl /std:c++17 /I../include simple_example.cpp /EHsc
```

## 注意事项

1. 首次使用会自动创建日志目录
2. 不调用 `init()` 会自动使用默认配置初始化
3. 程序退出前建议调用 `shutdown()` 确保日志全部写入
4. 多线程环境下是线程安全的
5. 日志文件达到大小限制后会自动轮转，旧文件会被重命名

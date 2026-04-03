// 简单使用示例 - 单文件版本
// 编译: g++ -std=c++17 -I../include simple_example.cpp -o simple_example

#include "business_log_single.h"
#include <iostream>

using namespace business_log;

int main() {
    // 初始化日志系统（可选，不调用会自动初始化）
    Config config;
    config.log_dir = "logs";              // 日志目录
    config.max_file_size = 30 * 1024 * 1024;  // 30MB
    config.max_files = 3;                 // 保留3个文件
    config.enable_console = true;         // 同时输出到控制台
    config.level = spdlog::level::debug;  // 日志级别
    
    init(config);

    std::cout << "=== 业务日志系统演示 ===" << std::endl;

    // 录制屏幕业务日志
    info(BusinessType::Screen, "开始录制屏幕");
    debug(BusinessType::Screen, "屏幕分辨率: 1920x1080, 帧率: 30fps");
    info(BusinessType::Screen, "屏幕录制进行中...");
    warn(BusinessType::Screen, "CPU使用率较高");
    info(BusinessType::Screen, "屏幕录制结束");

    // 桌面操作业务日志
    info(BusinessType::Desktop, "打开桌面窗口");
    debug(BusinessType::Desktop, "窗口句柄: 0x12345678");
    warn(BusinessType::Desktop, "桌面窗口被最小化");

    // 键盘录制业务日志
    info(BusinessType::Keyboard, "开始监听键盘输入");
    debug(BusinessType::Keyboard, "监听到按键: Ctrl+C");
    debug(BusinessType::Keyboard, "监听到按键: Ctrl+V");

    // 声音录制业务日志
    info(BusinessType::Audio, "开始录制音频");
    debug(BusinessType::Audio, "音频格式: PCM, 采样率: 44100Hz");
    error(BusinessType::Audio, "音频缓冲区溢出");

    // 刷新并关闭
    flush();
    shutdown();

    std::cout << "日志已写入到 logs/ 目录" << std::endl;
    std::cout << "  - logs/Screen.log (屏幕录制日志)" << std::endl;
    std::cout << "  - logs/Desktop.log (桌面操作日志)" << std::endl;
    std::cout << "  - logs/Keyboard.log (键盘录制日志)" << std::endl;
    std::cout << "  - logs/Audio.log (声音录制日志)" << std::endl;

    return 0;
}

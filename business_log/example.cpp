// 业务日志系统使用示例
// 演示如何根据不同业务类型写入对应的日志文件

#include "business_log_manager.h"
#include <iostream>
#include <thread>
#include <vector>

using namespace business_log;

// 示例1：基本使用 - 写入不同业务的日志
void basic_example() {
    std::cout << "=== 基本使用示例 ===" << std::endl;

    // 初始化业务日志系统（使用默认配置）
    init_business_log();

    // 写入屏幕录制业务日志
    business_info(BusinessType::Screen, "开始录制屏幕");
    business_debug(BusinessType::Screen, "屏幕分辨率: 1920x1080");
    business_info(BusinessType::Screen, "屏幕录制进行中...");

    // 写入桌面操作业务日志
    business_info(BusinessType::Desktop, "打开桌面");
    business_warn(BusinessType::Desktop, "桌面窗口已最小化");

    // 写入键盘录制业务日志
    business_info(BusinessType::Keyboard, "开始录制键盘输入");
    business_debug(BusinessType::Keyboard, "监听到按键: Ctrl+C");

    // 写入声音录制业务日志
    business_info(BusinessType::Audio, "开始录制音频");
    business_error(BusinessType::Audio, "音频设备初始化失败");

    std::cout << "日志已写入到 logs/ 目录下的各个业务日志文件" << std::endl;
    std::cout << std::endl;
}

// 示例2：自定义配置
void custom_config_example() {
    std::cout << "=== 自定义配置示例 ===" << std::endl;

    // 创建自定义配置
    BusinessLogConfig config;
    config.log_dir = "custom_logs";           // 自定义日志目录
    config.max_file_size = 10 * 1024 * 1024;  // 10MB
    config.max_files = 5;                     // 保留5个文件
    config.enable_console = true;             // 同时输出到控制台
    config.level = spdlog::level::debug;      // 设置日志级别为debug

    // 使用自定义配置初始化
    init_business_log(config);

    business_info(BusinessType::Screen, "使用自定义配置的日志");
    business_debug(BusinessType::Screen, "这是一条debug日志");

    std::cout << "自定义配置日志已写入到 custom_logs/ 目录" << std::endl;
    std::cout << std::endl;
}

// 示例3：多线程写入测试
void multi_thread_example() {
    std::cout << "=== 多线程写入示例 ===" << std::endl;

    BusinessLogConfig config;
    config.log_dir = "mt_logs";
    config.enable_console = false;
    init_business_log(config);

    std::vector<std::thread> threads;

    // 创建多个线程同时写入不同业务的日志
    for (int i = 0; i < 4; ++i) {
        threads.emplace_back([i]() {
            BusinessType type = static_cast<BusinessType>(i % 4);
            for (int j = 0; j < 100; ++j) {
                business_info(type, 
                    "线程 " + std::to_string(i) + " 写入日志 " + std::to_string(j));
            }
        });
    }

    for (auto& t : threads) {
        t.join();
    }

    std::cout << "多线程日志写入完成，共 4 个线程各写入 100 条日志" << std::endl;
    std::cout << std::endl;
}

// 示例4：日志级别控制
void log_level_example() {
    std::cout << "=== 日志级别控制示例 ===" << std::endl;

    BusinessLogConfig config;
    config.log_dir = "level_logs";
    config.level = spdlog::level::info;  // 默认info级别
    init_business_log(config);

    // 获取管理器实例
    auto& manager = BusinessLogManager::instance();

    // 写入不同级别的日志
    manager.info(BusinessType::Screen, "这是一条info日志");
    manager.debug(BusinessType::Screen, "这是一条debug日志（默认不会显示）");
    manager.warn(BusinessType::Screen, "这是一条warn日志");
    manager.error(BusinessType::Screen, "这是一条error日志");

    // 修改屏幕录制业务的日志级别为debug
    std::cout << "修改 Screen 业务日志级别为 debug..." << std::endl;
    manager.set_level(BusinessType::Screen, spdlog::level::debug);

    manager.debug(BusinessType::Screen, "现在debug日志可以显示了");
    manager.debug(BusinessType::Keyboard, "Keyboard业务的debug日志仍然不会显示");

    // 修改所有业务的日志级别
    std::cout << "修改所有业务日志级别为 debug..." << std::endl;
    manager.set_all_levels(spdlog::level::debug);

    manager.debug(BusinessType::Keyboard, "现在Keyboard的debug日志也可以显示了");

    std::cout << std::endl;
}

// 示例5：大文件轮转测试
void rotation_example() {
    std::cout << "=== 日志轮转示例 ===" << std::endl;

    BusinessLogConfig config;
    config.log_dir = "rotation_logs";
    config.max_file_size = 1 * 1024;  // 1KB 小文件便于测试轮转
    config.max_files = 3;
    init_business_log(config);

    // 写入足够多的日志以触发轮转
    for (int i = 0; i < 100; ++i) {
        business_info(BusinessType::Screen, 
            "这是第 " + std::to_string(i) + " 条日志，用于测试日志轮转功能。" +
            "添加一些填充内容使日志文件更快达到大小限制。" +
            "日志内容: xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx");
    }

    std::cout << "日志轮转测试完成" << std::endl;
    std::cout << "检查 rotation_logs/ 目录，应该能看到 Screen.log, Screen.1.log, Screen.2.log 等文件" << std::endl;
    std::cout << std::endl;
}

// 示例6：使用类方法风格
void class_style_example() {
    std::cout << "=== 类方法风格示例 ===" << std::endl;

    BusinessLogConfig config;
    config.log_dir = "class_logs";
    init_business_log(config);

    // 获取管理器实例，使用类方法风格
    auto& manager = BusinessLogManager::instance();

    manager.info(BusinessType::Screen, "使用类方法风格写入日志");
    manager.warn(BusinessType::Desktop, "桌面警告信息");
    manager.error(BusinessType::Audio, "音频错误信息");

    // 刷新所有日志
    manager.flush_all();
    std::cout << "日志已刷新" << std::endl;
    std::cout << std::endl;
}

int main() {
    std::cout << "========================================" << std::endl;
    std::cout << "    业务日志系统使用示例" << std::endl;
    std::cout << "========================================" << std::endl;
    std::cout << std::endl;

    try {
        // 运行各个示例
        basic_example();
        custom_config_example();
        multi_thread_example();
        log_level_example();
        rotation_example();
        class_style_example();

        std::cout << "========================================" << std::endl;
        std::cout << "所有示例运行完成！" << std::endl;
        std::cout << "========================================" << std::endl;

        // 关闭日志系统
        BusinessLogManager::instance().shutdown();

    } catch (const std::exception& ex) {
        std::cerr << "错误: " << ex.what() << std::endl;
        return 1;
    }

    return 0;
}

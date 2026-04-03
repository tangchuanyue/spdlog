#pragma once

#include <spdlog/spdlog.h>
#include <spdlog/sinks/rotating_file_sink.h>
#include <spdlog/sinks/stdout_color_sinks.h>

#include <memory>
#include <string>
#include <unordered_map>
#include <mutex>

namespace business_log {

// 业务类型枚举
enum class BusinessType {
    Screen,     // 录制屏幕
    Desktop,    // 打开桌面
    Keyboard,   // 录制键盘
    Audio       // 录制声音
};

// 将业务类型转换为字符串
inline const char* business_type_to_string(BusinessType type) {
    switch (type) {
        case BusinessType::Screen:   return "Screen";
        case BusinessType::Desktop:  return "Desktop";
        case BusinessType::Keyboard: return "Keyboard";
        case BusinessType::Audio:    return "Audio";
        default:                     return "Unknown";
    }
}

// 业务日志管理器配置
struct BusinessLogConfig {
    std::string log_dir = "logs";           // 日志目录
    size_t max_file_size = 30 * 1024 * 1024; // 单个文件最大30MB
    size_t max_files = 3;                    // 最多保留3个文件
    bool enable_console = false;             // 是否同时输出到控制台
    spdlog::level::level_enum level = spdlog::level::info; // 日志级别
};

// 多业务日志管理器
// 为每种业务类型创建独立的轮转日志文件
class BusinessLogManager {
public:
    // 获取单例实例
    static BusinessLogManager& instance();

    // 初始化日志管理器（应在程序启动时调用一次）
    void initialize(const BusinessLogConfig& config = BusinessLogConfig{});

    // 写入日志到指定业务类型
    // 参数:
    //   type - 业务类型
    //   level - 日志级别
    //   message - 日志消息
    void log(BusinessType type, spdlog::level::level_enum level, const std::string& message);

    // 便捷方法：写入 info 级别日志
    void info(BusinessType type, const std::string& message);

    // 便捷方法：写入 warn 级别日志
    void warn(BusinessType type, const std::string& message);

    // 便捷方法：写入 error 级别日志
    void error(BusinessType type, const std::string& message);

    // 便捷方法：写入 debug 级别日志
    void debug(BusinessType type, const std::string& message);

    // 设置指定业务类型的日志级别
    void set_level(BusinessType type, spdlog::level::level_enum level);

    // 设置所有业务类型的日志级别
    void set_all_levels(spdlog::level::level_enum level);

    // 刷新所有日志
    void flush_all();

    // 关闭所有日志（应在程序退出前调用）
    void shutdown();

private:
    BusinessLogManager() = default;
    ~BusinessLogManager() = default;

    BusinessLogManager(const BusinessLogManager&) = delete;
    BusinessLogManager& operator=(const BusinessLogManager&) = delete;

    // 获取或创建指定业务类型的 logger
    std::shared_ptr<spdlog::logger> get_logger(BusinessType type);

    // 创建 logger 名称
    std::string get_logger_name(BusinessType type);

    // 创建日志文件路径
    std::string get_log_filename(BusinessType type);

private:
    std::mutex mutex_;
    BusinessLogConfig config_;
    std::unordered_map<BusinessType, std::shared_ptr<spdlog::logger>> loggers_;
    bool initialized_ = false;
};

// 全局便捷函数

// 初始化业务日志系统
inline void init_business_log(const BusinessLogConfig& config = BusinessLogConfig{}) {
    BusinessLogManager::instance().initialize(config);
}

// 写入指定业务类型的日志
inline void business_log(BusinessType type, spdlog::level::level_enum level, const std::string& message) {
    BusinessLogManager::instance().log(type, level, message);
}

// 写入业务 info 日志
inline void business_info(BusinessType type, const std::string& message) {
    BusinessLogManager::instance().info(type, message);
}

// 写入业务 warn 日志
inline void business_warn(BusinessType type, const std::string& message) {
    BusinessLogManager::instance().warn(type, message);
}

// 写入业务 error 日志
inline void business_error(BusinessType type, const std::string& message) {
    BusinessLogManager::instance().error(type, message);
}

// 写入业务 debug 日志
inline void business_debug(BusinessType type, const std::string& message) {
    BusinessLogManager::instance().debug(type, message);
}

} // namespace business_log

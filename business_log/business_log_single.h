#pragma once

// 单文件版本 - 包含所有实现，方便直接集成到项目中
// 使用方法:
//   1. 包含此头文件
//   2. 调用 business_log::init() 初始化
//   3. 使用 business_log::info/warn/error/debug 写入日志

#include <spdlog/spdlog.h>
#include <spdlog/sinks/rotating_file_sink.h>
#include <spdlog/sinks/stdout_color_sinks.h>

#include <memory>
#include <string>
#include <unordered_map>
#include <mutex>
#include <vector>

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
struct Config {
    std::string log_dir = "logs";           // 日志目录
    size_t max_file_size = 30 * 1024 * 1024; // 单个文件最大30MB
    size_t max_files = 3;                    // 最多保留3个文件
    bool enable_console = false;             // 是否同时输出到控制台
    spdlog::level::level_enum level = spdlog::level::info; // 日志级别
};

// 多业务日志管理器
class BusinessLogManager {
public:
    static BusinessLogManager& instance() {
        static BusinessLogManager instance;
        return instance;
    }

    void init(const Config& config = Config{}) {
        std::lock_guard<std::mutex> lock(mutex_);
        
        if (initialized_) return;

        config_ = config;
        spdlog::details::os::create_dir(config_.log_dir);
        initialized_ = true;
    }

    void log(BusinessType type, spdlog::level::level_enum level, const std::string& message) {
        if (!initialized_) init();
        auto logger = get_logger(type);
        if (logger) logger->log(level, message);
    }

    void info(BusinessType type, const std::string& message) {
        log(type, spdlog::level::info, message);
    }

    void warn(BusinessType type, const std::string& message) {
        log(type, spdlog::level::warn, message);
    }

    void error(BusinessType type, const std::string& message) {
        log(type, spdlog::level::err, message);
    }

    void debug(BusinessType type, const std::string& message) {
        log(type, spdlog::level::debug, message);
    }

    void flush_all() {
        std::lock_guard<std::mutex> lock(mutex_);
        for (auto& [type, logger] : loggers_) {
            if (logger) logger->flush();
        }
    }

    void shutdown() {
        std::lock_guard<std::mutex> lock(mutex_);
        flush_all();
        loggers_.clear();
        spdlog::shutdown();
        initialized_ = false;
    }

private:
    BusinessLogManager() = default;
    ~BusinessLogManager() = default;
    BusinessLogManager(const BusinessLogManager&) = delete;
    BusinessLogManager& operator=(const BusinessLogManager&) = delete;

    std::shared_ptr<spdlog::logger> get_logger(BusinessType type) {
        std::lock_guard<std::mutex> lock(mutex_);

        auto it = loggers_.find(type);
        if (it != loggers_.end()) return it->second;

        std::string logger_name = std::string("business_") + business_type_to_string(type);
        std::string filename = config_.log_dir + "/" + business_type_to_string(type) + ".log";

        std::vector<spdlog::sink_ptr> sinks;

        // 轮转文件 sink
        auto file_sink = std::make_shared<spdlog::sinks::rotating_file_sink_mt>(
            filename, config_.max_file_size, config_.max_files);
        file_sink->set_level(config_.level);
        sinks.push_back(file_sink);

        // 控制台 sink（可选）
        if (config_.enable_console) {
            auto console_sink = std::make_shared<spdlog::sinks::stdout_color_sink_mt>();
            console_sink->set_level(config_.level);
            sinks.push_back(console_sink);
        }

        auto logger = std::make_shared<spdlog::logger>(logger_name, sinks.begin(), sinks.end());
        logger->set_level(config_.level);
        logger->set_pattern("[%Y-%m-%d %H:%M:%S.%e] [" + std::string(business_type_to_string(type)) + "] [%^%l%$] %v");
        spdlog::register_logger(logger);

        loggers_[type] = logger;
        return logger;
    }

private:
    std::mutex mutex_;
    Config config_;
    std::unordered_map<BusinessType, std::shared_ptr<spdlog::logger>> loggers_;
    bool initialized_ = false;
};

// 全局便捷函数

inline void init(const Config& config = Config{}) {
    BusinessLogManager::instance().init(config);
}

inline void log(BusinessType type, spdlog::level::level_enum level, const std::string& message) {
    BusinessLogManager::instance().log(type, level, message);
}

inline void info(BusinessType type, const std::string& message) {
    BusinessLogManager::instance().info(type, message);
}

inline void warn(BusinessType type, const std::string& message) {
    BusinessLogManager::instance().warn(type, message);
}

inline void error(BusinessType type, const std::string& message) {
    BusinessLogManager::instance().error(type, message);
}

inline void debug(BusinessType type, const std::string& message) {
    BusinessLogManager::instance().debug(type, message);
}

inline void flush() {
    BusinessLogManager::instance().flush_all();
}

inline void shutdown() {
    BusinessLogManager::instance().shutdown();
}

} // namespace business_log

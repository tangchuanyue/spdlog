#include "business_log_manager.h"

#include <spdlog/details/os.h>
#include <iostream>

namespace business_log {

BusinessLogManager& BusinessLogManager::instance() {
    static BusinessLogManager instance;
    return instance;
}

void BusinessLogManager::initialize(const BusinessLogConfig& config) {
    std::lock_guard<std::mutex> lock(mutex_);
    
    if (initialized_) {
        return;
    }

    config_ = config;

    // 创建日志目录
    spdlog::details::os::create_dir(config_.log_dir);

    initialized_ = true;
}

std::shared_ptr<spdlog::logger> BusinessLogManager::get_logger(BusinessType type) {
    std::lock_guard<std::mutex> lock(mutex_);

    auto it = loggers_.find(type);
    if (it != loggers_.end()) {
        return it->second;
    }

    // 创建新的 logger
    std::string logger_name = get_logger_name(type);
    std::string filename = get_log_filename(type);

    std::vector<spdlog::sink_ptr> sinks;

    // 添加轮转文件 sink
    auto file_sink = std::make_shared<spdlog::sinks::rotating_file_sink_mt>(
        filename, 
        config_.max_file_size,  // 30MB
        config_.max_files       // 保留3个文件
    );
    file_sink->set_level(config_.level);
    sinks.push_back(file_sink);

    // 如果需要，添加控制台 sink
    if (config_.enable_console) {
        auto console_sink = std::make_shared<spdlog::sinks::stdout_color_sink_mt>();
        console_sink->set_level(config_.level);
        sinks.push_back(console_sink);
    }

    // 创建 logger
    auto logger = std::make_shared<spdlog::logger>(logger_name, sinks.begin(), sinks.end());
    logger->set_level(config_.level);

    // 设置日志格式: [时间] [业务类型] [级别] 消息
    logger->set_pattern("[%Y-%m-%d %H:%M:%S.%e] [" + std::string(business_type_to_string(type)) + "] [%^%l%$] %v");

    // 注册到 spdlog
    spdlog::register_logger(logger);

    loggers_[type] = logger;
    return logger;
}

std::string BusinessLogManager::get_logger_name(BusinessType type) {
    return std::string("business_") + business_type_to_string(type);
}

std::string BusinessLogManager::get_log_filename(BusinessType type) {
    return config_.log_dir + "/" + business_type_to_string(type) + ".log";
}

void BusinessLogManager::log(BusinessType type, spdlog::level::level_enum level, const std::string& message) {
    if (!initialized_) {
        initialize();
    }

    auto logger = get_logger(type);
    if (logger) {
        logger->log(level, message);
    }
}

void BusinessLogManager::info(BusinessType type, const std::string& message) {
    log(type, spdlog::level::info, message);
}

void BusinessLogManager::warn(BusinessType type, const std::string& message) {
    log(type, spdlog::level::warn, message);
}

void BusinessLogManager::error(BusinessType type, const std::string& message) {
    log(type, spdlog::level::err, message);
}

void BusinessLogManager::debug(BusinessType type, const std::string& message) {
    log(type, spdlog::level::debug, message);
}

void BusinessLogManager::set_level(BusinessType type, spdlog::level::level_enum level) {
    std::lock_guard<std::mutex> lock(mutex_);

    auto it = loggers_.find(type);
    if (it != loggers_.end() && it->second) {
        it->second->set_level(level);
    }
}

void BusinessLogManager::set_all_levels(spdlog::level::level_enum level) {
    std::lock_guard<std::mutex> lock(mutex_);

    for (auto& [type, logger] : loggers_) {
        if (logger) {
            logger->set_level(level);
        }
    }
}

void BusinessLogManager::flush_all() {
    std::lock_guard<std::mutex> lock(mutex_);

    for (auto& [type, logger] : loggers_) {
        if (logger) {
            logger->flush();
        }
    }
}

void BusinessLogManager::shutdown() {
    std::lock_guard<std::mutex> lock(mutex_);

    flush_all();
    loggers_.clear();
    spdlog::shutdown();
    initialized_ = false;
}

} // namespace business_log

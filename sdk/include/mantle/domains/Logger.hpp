#pragma once

#include "Core.hpp"

namespace mantle::sdk {

class Logger {
public:
    explicit Logger(const MantleLoggerApi* api = nullptr) : api_(api) {}
    void info(const std::string& plugin, const std::string& msg) const {
        if (api_ && api_->info) api_->info(plugin.c_str(), msg.c_str());
    }
    void warn(const std::string& plugin, const std::string& msg) const {
        if (api_ && api_->warn) api_->warn(plugin.c_str(), msg.c_str());
    }
    void error(const std::string& plugin, const std::string& msg) const {
        if (api_ && api_->error) api_->error(plugin.c_str(), msg.c_str());
    }
    void debug(const std::string& plugin, const std::string& msg) const {
        if (api_ && api_->debug) api_->debug(plugin.c_str(), msg.c_str());
    }
    bool isDebugEnabled() const {
        if (!detail::hasFn(api_, offsetof(MantleLoggerApi, isDebugEnabled), &MantleLoggerApi::isDebugEnabled)) return false;
        return api_->isDebugEnabled();
    }
    void trace(const std::string& pluginName, const std::string& msg) const {
        if (!detail::hasFn(api_, offsetof(MantleLoggerApi, trace), &MantleLoggerApi::trace)) return;
        api_->trace(pluginName.c_str(), msg.c_str());
    }
    const MantleLoggerApi* raw() const { return api_; }

private:
    const MantleLoggerApi* api_ = nullptr;
};

} // namespace mantle::sdk

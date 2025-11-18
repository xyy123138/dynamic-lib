#pragma once
#include "plugin_loader.h"
#include <memory>
#include <string>
#include <unordered_map>

class PluginFactory {
public:
    // 加载插件库并注册
    bool registerPlugin(const std::string& name, const std::string& path);

    // 创建插件实例
    std::unique_ptr<IPlugin> create(const std::string& name);

    // 卸载所有插件
    void unloadAll();

private:
    std::unordered_map<std::string, std::unique_ptr<PluginLoader>> m_loaders;
};
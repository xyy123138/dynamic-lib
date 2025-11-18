// plugin_loader.h
#ifndef PLUGIN_LOADER_H
#define PLUGIN_LOADER_H

#include "plugin_interface.h"
#include <string>
#include <memory>
#include <dlfcn.h>


class PluginLoader {
public:
    PluginLoader();
    ~PluginLoader();


    // 1. 加载动态库
    bool createHandle(const std::string& pluginPath);

    // 2. 创建插件实例
    IPlugin* createInstance();

    // 3. 销毁插件实例
    void destroyInstance(IPlugin* plugin);

    // 4. 卸载动态库
    void destroyHandle();
    
    // 检查是否已加载
    bool isLoaded() const;
    
    // 获取错误信息
    std::string getError() const;

private:
    void* m_handle;
    std::string m_error;
    bool m_loaded;
    
    CreatePluginFunc m_createFunc;
    DestroyPluginFunc m_destroyFunc;
};

#endif
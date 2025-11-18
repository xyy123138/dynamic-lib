// plugin_loader.cpp
#include "plugin_loader.h"
#include <iostream>

PluginLoader::PluginLoader() 
    : m_handle(nullptr), m_loaded(false), 
      m_createFunc(nullptr), m_destroyFunc(nullptr) {
}

PluginLoader::~PluginLoader() {
    //unload();
}


bool PluginLoader::createHandle(const std::string& pluginPath) {
    destroyHandle();
    m_handle = dlopen(pluginPath.c_str(), RTLD_LAZY);
    if (!m_handle) {
        m_error = dlerror();
        return false;
    }
    m_createFunc = (CreatePluginFunc)dlsym(m_handle, "createPlugin");
    m_destroyFunc = (DestroyPluginFunc)dlsym(m_handle, "destroyPlugin");
    if (!m_createFunc || !m_destroyFunc) {
        m_error = "Invalid plugin: missing create/destroy functions";
        destroyHandle();
        return false;
    }
    m_loaded = true;
    return true;
}

IPlugin* PluginLoader::createInstance() {
    if (!m_loaded || !m_createFunc) return nullptr;
    return m_createFunc();
}

void PluginLoader::destroyInstance(IPlugin* plugin) {
    if (m_destroyFunc && plugin) m_destroyFunc(plugin);
}

void PluginLoader::destroyHandle() {
    if (m_handle) {
        dlclose(m_handle);
        m_handle = nullptr;
    }
    m_loaded = false;
    m_createFunc = nullptr;
    m_destroyFunc = nullptr;
}




// bool PluginLoader::load(const std::string& pluginPath) {
//     unload(); // 先卸载已加载的插件

//     m_handle = dlopen(pluginPath.c_str(), RTLD_LAZY);
//     if (!m_handle) {
//         m_error = dlerror();
//         return false;
//     }
    
//     m_createFunc = (CreatePluginFunc)dlsym(m_handle, "createPlugin");
//     m_destroyFunc = (DestroyPluginFunc)dlsym(m_handle, "destroyPlugin");


//     if (!m_createFunc || !m_destroyFunc) {
//         m_error = "Invalid plugin: missing create/destroy functions";
//         unload();
//         return false;
//     }
    
//     m_loaded = true;
//     return true;
// }

// void PluginLoader::unload() {
//     if (m_handle) {

//         dlclose(m_handle);
//         m_handle = nullptr;
//     }
    
//     m_loaded = false;
//     m_createFunc = nullptr;
//     m_destroyFunc = nullptr;
// }

// std::unique_ptr<IPlugin> PluginLoader::createInstance() {
//     if (!m_loaded || !m_createFunc) {
//         return nullptr;
//     }
    
//     IPlugin* plugin = m_createFunc();
//     if (!plugin) {
//         return nullptr;
//     }
    
//     return std::unique_ptr<IPlugin>(plugin);
// }


bool PluginLoader::isLoaded() const {
    return m_loaded;
}

std::string PluginLoader::getError() const {
    return m_error;
}
// main.cpp
//#include "plugin_factory.h"
#include <iostream>
#include <vector>
#include <filesystem>
#include "plugin_loader.h"

int main() {
    // PluginLoader loader;
    
    // // 加载插件
    // std::string pluginPath = "./libsample_plugin.so";
    
    // if (!loader.load(pluginPath)) {
    //     std::cerr << "Failed to load plugin: " << loader.getError() << std::endl;
    //     return 1;
    // }
    
    // // 创建插件实例
    // auto plugin = loader.createInstance();
    // if (!plugin) {
    //     std::cerr << "Failed to create plugin instance" << std::endl;
    //     return 1;
    // }
    
    // // 使用插件
    // std::cout << "Plugin: " << plugin->getName() 
    //           << " Version: " << plugin->getVersion() << std::endl;
    
    // plugin->initialize();
    // plugin->execute();
    // plugin->shutdown();
    

    // PluginFactory factory;
    // factory.registerPlugin("sample", "./libsample_plugin.so");
    // auto plugin = factory.create("sample");
    // if (plugin) {
    //     plugin->initialize();
    //     plugin->execute();
    //     plugin->shutdown();
    //     std::cout << "Plugin: " << plugin->getName() 
    //           << " Version: " << plugin->getVersion() << std::endl;
    // }
    //factory.unloadAll();

    PluginLoader loader;

    // 1. 加载动态库
    if (!loader.createHandle("./libsample_plugin.so")) {
        std::cerr << "Failed to load plugin: " << loader.getError() << std::endl;
        return 1;
    }

    // 2. 创建插件实例
    auto plugin = loader.createInstance();
    if (!plugin) {
        std::cerr << "Failed to create plugin instance" << std::endl;
        loader.destroyHandle();
        return 1;
    }

    // 使用插件
    plugin->initialize();
    plugin->execute();
    plugin->shutdown();

    // 3. 销毁插件实例
    loader.destroyInstance(plugin);

    // 4. 卸载动态库
    loader.destroyHandle();

    return 0;
}
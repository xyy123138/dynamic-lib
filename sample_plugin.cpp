// sample_plugin.cpp
#include "sample_plugin.h"
#include <iostream>

std::string SamplePlugin::getName() const {
    return "Sample Plugin";
}

std::string SamplePlugin::getVersion() const {
    return "1.0.0";
}

void SamplePlugin::initialize() {
    std::cout << "SamplePlugin initialized!" << std::endl;
}

void SamplePlugin::execute() {
    std::cout << "SamplePlugin executing..." << std::endl;
}

void SamplePlugin::shutdown() {
    std::cout << "SamplePlugin shutdown!" << std::endl;
}

// 导出函数实现
extern "C" {
    IPlugin* createPlugin() {
        return new SamplePlugin();
    }
    
    void destroyPlugin(IPlugin* plugin) {
        if (plugin) {
            delete plugin;
        }
    }
}
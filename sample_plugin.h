// sample_plugin.h
#ifndef SAMPLE_PLUGIN_H
#define SAMPLE_PLUGIN_H

#include "plugin_interface.h"

class SamplePlugin : public IPlugin {
public:
    std::string getName() const override;
    std::string getVersion() const override;
    void initialize() override;
    void execute() override;
    void shutdown() override;
};

// 导出函数
extern "C" {
    IPlugin* createPlugin();
    void destroyPlugin(IPlugin* plugin);
}

#endif
#include "plugin_factory.h"

bool PluginFactory::registerPlugin(const std::string& name, const std::string& path) {
    auto loader = std::make_unique<PluginLoader>();
    if (!loader->load(path)) {
        return false;
    }
    m_loaders[name] = std::move(loader);
    return true;
}

std::unique_ptr<IPlugin> PluginFactory::create(const std::string& name) {
    auto it = m_loaders.find(name);
    if (it != m_loaders.end()) {
        return it->second->createInstance();
    }
    return nullptr;
}

void PluginFactory::unloadAll() {
    m_loaders.clear();
}
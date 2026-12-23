#pragma once

#include <map>
#include <memory>
#include <string>

template <typename Resource>
class ResourceHolder {
private:
    std::map<std::string, std::unique_ptr<Resource>> m_resources;
public:
    const Resource& get(const std::string& path) {
        auto index = m_resources.find(path);
        if (index != m_resources.end())return *(index->second);
        else {
            auto resource = std::make_unique<Resource>(path);
            m_resources[path] = std::move(resource);
            return *(m_resources[path]);
        }
    }
    ResourceHolder() = default;
    ResourceHolder(const ResourceHolder&) = delete;
    ResourceHolder& operator=(const ResourceHolder&) = delete;

};

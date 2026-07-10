#pragma once
#include <unordered_map>
#include <string>
#include <vector>

class KVCachePool {
public:
    KVCachePool() = default;
    void allocateCache(const std::string& sessionId, size_t size);
    void freeCache(const std::string& sessionId);
    std::vector<float> getCache(const std::string& sessionId) const;
    size_t getTotalSize() const { return totalSize_; }

private:
    std::unordered_map<std::string, std::vector<float>> caches_;
    size_t totalSize_ = 0;
};

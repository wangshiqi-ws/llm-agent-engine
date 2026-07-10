#include "KVCachePool.h"
#include <iostream>

void KVCachePool::allocateCache(const std::string& sessionId, size_t size) {
    if (caches_.find(sessionId) != caches_.end()) {
        std::cout << "[KVCachePool] Cache for " << sessionId << " already exists." << std::endl;
        return;
    }
    caches_[sessionId].resize(size, 0.0f);
    totalSize_ += size;
    std::cout << "[KVCachePool] Allocated cache for " << sessionId << " size=" << size << std::endl;
}

void KVCachePool::freeCache(const std::string& sessionId) {
    auto it = caches_.find(sessionId);
    if (it != caches_.end()) {
        totalSize_ -= it->second.size();
        caches_.erase(it);
        std::cout << "[KVCachePool] Freed cache for " << sessionId << std::endl;
    }
}

std::vector<float> KVCachePool::getCache(const std::string& sessionId) const {
    auto it = caches_.find(sessionId);
    if (it != caches_.end()) {
        return it->second;
    }
    return {};
}

#pragma once
#include <string>
#include "KVCachePool.h"

class InferenceEngine {
public:
    static InferenceEngine& getInstance();

    bool loadModel(const std::string& modelPath);
    std::string generate(const std::string& prompt);
    KVCachePool& getCachePool();

    InferenceEngine(const InferenceEngine&) = delete;
    InferenceEngine& operator=(const InferenceEngine&) = delete;

private:
    InferenceEngine();
    ~InferenceEngine();

    std::string model_path_;
    KVCachePool cachePool_;
};

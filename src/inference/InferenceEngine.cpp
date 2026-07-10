#include "InferenceEngine.h"
#include <iostream>
#include <string>
#include <cstdio>
#include <memory>
#include <array>
#include <stdexcept>

static std::string execCommand(const std::string& cmd) {
    std::array<char, 128> buffer;
    std::string result;
    FILE* pipe = popen(cmd.c_str(), "r");
    if (!pipe) {
        throw std::runtime_error("popen() failed!");
    }
    while (fgets(buffer.data(), buffer.size(), pipe) != nullptr) {
        result += buffer.data();
    }
    pclose(pipe);
    return result;
}

InferenceEngine& InferenceEngine::getInstance() {
    static InferenceEngine instance;
    return instance;
}

InferenceEngine::InferenceEngine() {
    std::cout << "[InferenceEngine] Initialized (using Python llama-cpp-python backend)." << std::endl;
}

InferenceEngine::~InferenceEngine() {
    std::cout << "[InferenceEngine] Destroyed." << std::endl;
}

bool InferenceEngine::loadModel(const std::string& modelPath) {
    std::cout << "[InferenceEngine] Model path set to: " << modelPath << std::endl;
    model_path_ = modelPath;
    return true;
}

std::string InferenceEngine::generate(const std::string& prompt) {
    if (model_path_.empty()) {
        return "[ERROR] Model not loaded.";
    }

    // 转义双引号
    std::string safe_prompt = prompt;
    size_t pos = 0;
    while ((pos = safe_prompt.find('"', pos)) != std::string::npos) {
        safe_prompt.replace(pos, 1, "\\\"");
        pos += 2;
    }

    std::string python_script = "/home/wsluser/llm_agent_engine/llama_api.py";
    // 直接使用虚拟环境中的 python3 绝对路径，不需要 source
    std::string cmd = "/home/wsluser/llm_agent_engine/venv/bin/python3 " + python_script + " \"" + safe_prompt + "\" 2>/dev/null";

    std::cout << "[InferenceEngine] Executing Python backend..." << std::endl;
    try {
        std::string output = execCommand(cmd);
        while (!output.empty() && (output.back() == '\n' || output.back() == '\r')) {
            output.pop_back();
        }
        if (output.empty()) {
            return "[ERROR] No output from Python backend.";
        }
        return output;
    } catch (const std::exception& e) {
        std::cerr << "[InferenceEngine] Error: " << e.what() << std::endl;
        return "[ERROR] Command execution failed.";
    }
}

KVCachePool& InferenceEngine::getCachePool() {
    return cachePool_;
}

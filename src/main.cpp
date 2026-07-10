#include <iostream>
#include <string>
#include "inference/InferenceEngine.h"
#include "agent/AgentFSM.h"
#include "sandbox/Sandbox.h"

int main() {
    std::cout << "========================================" << std::endl;
    std::cout << "=== LLM Agent Engine (llama-cli backend) ===" << std::endl;
    std::cout << "========================================" << std::endl;

    auto& engine = InferenceEngine::getInstance();

    std::string model_path = "/home/wsluser/llm_agent_engine/models/qwen2.5-0.5b-instruct-q4_0.gguf";

    std::cout << "[Main] Model path: " << model_path << std::endl;

    if (!engine.loadModel(model_path)) {
        std::cerr << "[Main] Failed to load model. Exiting." << std::endl;
        return 1;
    }

    std::cout << "[Main] Model loaded successfully!" << std::endl;
    std::cout << std::endl;

    AgentFSM agent;
    agent.run("用户问题：今天天气怎么样？");

    ToolSandbox sandbox;
    sandbox.execute("ls -la");

    return 0;
}

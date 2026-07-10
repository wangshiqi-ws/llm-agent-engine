#include "AgentFSM.h"
#include "inference/InferenceEngine.h"
#include <iostream>
#include <chrono>
#include <thread>

AgentFSM::AgentFSM() { std::cout << "[AgentFSM] Created" << std::endl; }

void AgentFSM::run(const std::string& userInput) {
    std::cout << "[AgentFSM] Starting with user input: " << userInput << std::endl;
    stepCount_ = 0;
    currentState_ = Thought{"用户问题：" + userInput};
    while (stepCount_ < maxSteps_) {
        stepCount_++;
        std::cout << std::endl << "[AgentFSM] ===== Step " << stepCount_ << " =====" << std::endl;
        std::visit([this](auto&& state) {
            using T = std::decay_t<decltype(state)>;
            if constexpr (std::is_same_v<T, Thought>) currentState_ = processThought(state);
            else if constexpr (std::is_same_v<T, Action>) currentState_ = processAction(state);
            else if constexpr (std::is_same_v<T, Observation>) currentState_ = processObservation(state);
            else if constexpr (std::is_same_v<T, FinalAnswer>) processFinal(state);
        }, currentState_);
        if (std::holds_alternative<FinalAnswer>(currentState_)) break;
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
    if (stepCount_ >= maxSteps_ && !std::holds_alternative<FinalAnswer>(currentState_))
        std::cout << "[AgentFSM] Reached max steps without final answer." << std::endl;
}

State AgentFSM::processThought(const Thought& thought) {
    std::cout << "[AgentFSM] 💭 Thought: " << thought.text << std::endl;
    auto& engine = InferenceEngine::getInstance();
    std::string prompt = "你是一个智能助手。请根据用户问题决定下一步动作。\n" + thought.text + "\n动作：";
    std::string response = engine.generate(prompt);
    std::cout << "[AgentFSM] 🤖 LLM Response: " << response << std::endl;
    return Action{"weather_api", "city=Beijing"};
}

State AgentFSM::processAction(const Action& action) {
    std::cout << "[AgentFSM] ⚡ Action: " << action.toolName << "(" << action.params << ")" << std::endl;
    return Observation{"天气晴朗，温度 25°C，适合外出活动。"};
}

State AgentFSM::processObservation(const Observation& obs) {
    std::cout << "[AgentFSM] 👀 Observation: " << obs.result << std::endl;
    auto& engine = InferenceEngine::getInstance();
    std::string prompt = "基于观察结果给出最终回答：\n" + obs.result + "\n回答：";
    std::string response = engine.generate(prompt);
    std::cout << "[AgentFSM] 🤖 LLM Response: " << response << std::endl;
    return FinalAnswer{"根据观察结果，" + obs.result + " 这是最终答案。"};
}

void AgentFSM::processFinal(const FinalAnswer& answer) {
    std::cout << "[AgentFSM] ✅ Final Answer: " << answer.answer << std::endl;
}

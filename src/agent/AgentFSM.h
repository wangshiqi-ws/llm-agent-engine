#pragma once
#include <string>
#include <variant>

struct Thought { std::string text; };
struct Action { std::string toolName; std::string params; };
struct Observation { std::string result; };
struct FinalAnswer { std::string answer; };

using State = std::variant<Thought, Action, Observation, FinalAnswer>;

class AgentFSM {
public:
    AgentFSM();
    void run(const std::string& userInput);

private:
    State processThought(const Thought& thought);
    State processAction(const Action& action);
    State processObservation(const Observation& obs);
    void processFinal(const FinalAnswer& answer);

    State currentState_;
    int maxSteps_ = 5;
    int stepCount_ = 0;
};

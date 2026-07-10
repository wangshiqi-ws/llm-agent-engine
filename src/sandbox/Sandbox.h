#pragma once
#include <string>

class ToolSandbox {
public:
    ToolSandbox();
    ~ToolSandbox();
    std::string execute(const std::string& command);
};

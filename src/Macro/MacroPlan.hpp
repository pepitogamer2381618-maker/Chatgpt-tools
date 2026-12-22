#pragma once

#include <cstddef>
#include <string>
#include <vector>

namespace chatgpt_tools::macro {

struct TapInput {
    int frame = 0;
    bool pressed = true;
};

struct MacroPlan {
    std::string name;
    std::vector<TapInput> inputs;
};

// Builds a deterministic practice plan from obstacle frame estimates.
// This is a local placeholder/planner, not an AI model or level scanner.
MacroPlan generatePracticePlan(
    const std::string& name,
    const std::vector<int>& obstacleFrames,
    std::size_t requestedInputs,
    int safetyOffsetFrames = 2
);

} // namespace chatgpt_tools::macro

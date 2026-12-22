#include "MacroPlan.hpp"

#include <algorithm>
#include <utility>

namespace chatgpt_tools::macro {

MacroPlan generatePracticePlan(
    const std::string& name,
    const std::vector<int>& obstacleFrames,
    std::size_t requestedInputs,
    int safetyOffsetFrames
) {
    MacroPlan plan;
    plan.name = name.empty() ? "Nueva macro" : name;

    if (requestedInputs == 0 || obstacleFrames.empty()) {
        return plan;
    }

    std::vector<int> frames = obstacleFrames;
    std::sort(frames.begin(), frames.end());
    frames.erase(std::unique(frames.begin(), frames.end()), frames.end());

    const auto count = std::min(requestedInputs, frames.size());
    plan.inputs.reserve(count);

    for (std::size_t i = 0; i < count; ++i) {
        const int frame = std::max(0, frames[i] - std::max(0, safetyOffsetFrames));
        plan.inputs.push_back(TapInput{frame, true});
    }

    return plan;
}

} // namespace chatgpt_tools::macro

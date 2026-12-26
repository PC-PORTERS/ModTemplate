#pragma once

#include "SplatModApi.hpp"

namespace SplatModTemplate {

struct ModState {
    const SplatModHost* Host{nullptr};
    SplatModHookHandle MenuHandle{0};
    SplatModHookHandle DummyHookHandle{0};
    SplatModGuestOrig DummyOriginal{nullptr};
    bool ExampleEnabled{false};
    int ExampleValue{50};
};

ModState& GetState();

} // namespace SplatModTemplate

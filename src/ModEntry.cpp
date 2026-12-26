#include "ModState.hpp"

namespace SplatModTemplate {

ModState& GetState() {
    static ModState State;
    return State;
}

// Replace with a real guest PowerPC address before enabling the hook.
constexpr uint32_t DummyGuestAddr = 0x02000100u;
constexpr bool EnableDummyHook = false;

static void OnDummyGuestCall(CPUState* Cpu, uint32_t GuestAddr) {
    (void)GuestAddr;

    // Code here runs before the original guest function (read/modify r3..r10, etc.).
    ModState& State = GetState();
    if (State.DummyOriginal) {
        State.DummyOriginal(Cpu);
    }

    // Code here runs after the original function (e.g. tweak the return value in r3).
    if (Cpu && State.ExampleEnabled) {
        Cpu->r[3] += static_cast<uint32_t>(State.ExampleValue);
    }
}

static int DrawMainPage(const SplatModUi* Ui, void*) {
    if (!Ui) return SPLATMOD_MENU_STAY;

    ModState& State = GetState();
    if (Ui->text_wrapped) {
        Ui->text_wrapped(Ui->user, "Minimal template mod for SplatPC.");
    }
    if (Ui->separator) Ui->separator(Ui->user);

    if (Ui->checkbox) {
        Ui->checkbox(Ui->user, "Enable example option", &State.ExampleEnabled);
    }
    if (Ui->slider_int) {
        Ui->slider_int(Ui->user, "Example value", &State.ExampleValue, 0, 100, "%d%%");
    }

    return SPLATMOD_MENU_STAY;
}

} // namespace SplatModTemplate

SPLATMOD_EXPORT const SplatModInfo* splatmod_info(void) {
    static const SplatModInfo Info = {
        SPLATMOD_ABI_VERSION,
        "com.example.splat_mod_template",
        "SplatMod Template",
        "1.0.0",
        "YourName",
    };
    return &Info;
}

SPLATMOD_EXPORT bool splatmod_init(const SplatModHost* Host) {
    using namespace SplatModTemplate;
    if (!Host || Host->abi_version != SPLATMOD_ABI_VERSION) return false;

    ModState& State = GetState();
    State.Host = Host;

    if (Host->set_menu_page) {
        State.MenuHandle = Host->set_menu_page("Template Mod", &DrawMainPage, nullptr);
    }
    if constexpr (EnableDummyHook) {
        if (Host->hook_guest) {
            State.DummyHookHandle =
                Host->hook_guest(DummyGuestAddr, &OnDummyGuestCall, &State.DummyOriginal, SPLATMOD_PRIORITY_MEDIUM);
        }
    }
    if (Host->log) {
        Host->log(SPLATMOD_LOG_INFO, "template_mod", "Initialized (game rev %u)", Host->game_revision);
    }
    return true;
}

SPLATMOD_EXPORT void splatmod_shutdown(void) {
    using namespace SplatModTemplate;
    ModState& State = GetState();

    if (State.Host && State.Host->unhook_guest && State.DummyHookHandle != 0) {
        State.Host->unhook_guest(State.DummyHookHandle);
    }
    if (State.Host && State.Host->unhook_extension && State.MenuHandle != 0) {
        State.Host->unhook_extension(State.MenuHandle);
    }
    State.DummyHookHandle = 0;
    State.DummyOriginal = nullptr;
    State.MenuHandle = 0;
    State.Host = nullptr;
}

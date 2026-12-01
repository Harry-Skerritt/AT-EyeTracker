//
// Created by Harry Skerritt on 01/12/2026.
//

#ifndef SHORTCUTKEYS_H
#define SHORTCUTKEYS_H
#include <cstdint>
#include <string>

enum class ModifierKey : uint32_t {
    None  = 0,
    Ctrl  = 1u << 0,
    Shift = 1u << 1,
    Alt   = 1u << 2,
    Super = 1u << 3,
};

inline ModifierKey operator|(ModifierKey a, ModifierKey b) {
    return static_cast<ModifierKey>(static_cast<uint32_t>(a) | static_cast<uint32_t>(b));
}

inline ModifierKey operator&(ModifierKey a, ModifierKey b) {
    return static_cast<ModifierKey>(static_cast<uint32_t>(a) & static_cast<uint32_t>(b));
}

inline ModifierKey& operator|=(ModifierKey& a, ModifierKey b) {
    a = a | b;
    return a;
}

inline bool HasModifier(ModifierKey flags, ModifierKey bit) {
    return (static_cast<uint32_t>(flags) & static_cast<uint32_t>(bit)) != 0;
}

inline static const char* GetNormalisedShortcut( std::string key, ModifierKey modifier = ModifierKey::None ) {
    static thread_local std::string out;
    out.clear();

    auto append_part = [&](const char* part) {
        if (!out.empty()) {
            out += "+";
        }
        out += part;
    };

#if defined(__APPLE__)
    if (HasModifier(modifier, ModifierKey::Super))  append_part("Cmd");
    if (HasModifier(modifier, ModifierKey::Alt))    append_part("Option");
    if (HasModifier(modifier, ModifierKey::Shift))  append_part("Shift");
    if (HasModifier(modifier, ModifierKey::Ctrl))   append_part("Ctrl");
#elif defined(_WIN32)
    if (HasModifier(modifier, ModifierKey::Ctrl))  append_part("Ctrl");
    if (HasModifier(modifier, ModifierKey::Alt))   append_part("Alt");
    if (HasModifier(modifier, ModifierKey::Shift)) append_part("Shift");
    if (HasModifier(modifier, ModifierKey::Super)) append_part("Windows");
#else
    if (HasModifier(modifier, ModifierKey::Ctrl))  append_part("Ctrl");
    if (HasModifier(modifier, ModifierKey::Alt))   append_part("Alt");
    if (HasModifier(modifier, ModifierKey::Shift)) append_part("Shift");
    if (HasModifier(modifier, ModifierKey::Super)) append_part("Super");
#endif

    if (!key.empty()) {
        if (key.size() == 1 && key[0] >= 'a' && key[0] <= 'z') {
            key[0] = static_cast<char>(key[0] - ('a' - 'A'));
        }
        append_part(key.c_str());
    }

    return out.c_str();
}


#endif //SHORTCUTKEYS_H

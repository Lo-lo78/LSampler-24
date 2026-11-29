// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <juce_gui_basics/juce_gui_basics.h>
#include <array>

namespace lsampler::shortcuts
{
// Stable command IDs, not display names or row numbers, are persisted.
struct Chord
{
    int code = 0, mods = 0;
    bool operator== (const Chord&) const = default;
};
inline constexpr Chord disabledChord {};
constexpr int alt = juce::ModifierKeys::altModifier;
constexpr int ctrl = juce::ModifierKeys::ctrlModifier;
constexpr int shift = juce::ModifierKeys::shiftModifier;
constexpr int command = juce::ModifierKeys::commandModifier;
constexpr int modifierMask = alt | ctrl | shift | command;
using K = juce::KeyPress;
struct Definition { const char* id; const char* name; Chord original; };
inline const std::array definitions {
    Definition {"theme", "Toggle Standard / Keyboard theme", {'K', ctrl | alt}},
    Definition {"automation", "Toggle parameter automation", {'A', ctrl | shift}},
    Definition {"killAutomation", "Deactivate all automations", {'A', alt | shift}},
    Definition {"grid", "Focus Slots / Grid", {'L', alt}},
    Definition {"valuePaste", "Focus Value / Paste Slot or media", {'V', alt}},
    Definition {"macro", "Bank Macro", {'K', alt}},
    Definition {"macroMode", "Bank Macro Relative / Set All", {'U', alt}},
    Definition {"global", "Global output", {'G', alt}},
    Definition {"fx", "Master FX", {'F', alt}},
    Definition {"slice", "Slice Editor", {'E', alt}},
    Definition {"sampleSet", "Sample Set", {'M', alt}},
    Definition {"advanced", "Advanced", {'T', alt}},
    Definition {"help", "Help", {'H', alt}},
    Definition {"about", "About", {'A', alt}},
    Definition {"preview", "Toggle audition / DAW Space", {'P', alt}},
    Definition {"import", "Load Sample", {'O', alt}},
    Definition {"loadSlot", "Load Slot", {'S', alt}},
    Definition {"loadBank", "Load Bank", {'B', alt}},
    Definition {"saveSlot", "Save Slot", {'S', alt | shift}},
    Definition {"saveBank", "Save Bank", {'B', alt | shift}},
    Definition {"saveSlotAlias", "Save Slot (alternate)", {'S', ctrl}},
    Definition {"saveBankAlias", "Save Bank (alternate)", {'S', ctrl | shift}},
    Definition {"loop", "Toggle main loop", {'L', alt | shift}},
    Definition {"rename", "Rename Slot", {'R', alt}},
    Definition {"copy", "Copy Slot", {'C', alt}},
    Definition {"cut", "Cut Slot", {'X', alt}},
    Definition {"properties", "Slot Properties", {K::returnKey, alt}},
    Definition {"clearBank", "Clear Bank", {K::deleteKey, alt}},
    Definition {"clearSlot", "Clear Slot", {K::deleteKey, 0}},
    Definition {"reset", "Reset parameter", {K::backspaceKey, 0}},
    Definition {"previousPage", "Previous category at first parameter", {K::leftKey, alt | shift}},
    Definition {"nextPage", "Next category at first parameter", {K::rightKey, alt | shift}},
    Definition {"previousLoop", "Previous subloop", {K::upKey, alt | shift}},
    Definition {"nextLoop", "Next subloop", {K::downKey, alt | shift}},
    Definition {"previousSlot", "Previous loaded Slot", {K::upKey, ctrl}},
    Definition {"nextSlot", "Next loaded Slot", {K::downKey, ctrl}},
    Definition {"scrubBack", "Scrub sample backwards", {K::leftKey, ctrl}},
    Definition {"scrubForward", "Scrub sample forwards", {K::rightKey, ctrl}},
    Definition {"up", "Increase value / previous Keyboard block", {K::upKey, alt}},
    Definition {"down", "Decrease value / next Keyboard block", {K::downKey, alt}},
    Definition {"stepDown", "Decrease Step", {K::leftKey, alt}},
    Definition {"stepUp", "Increase Step", {K::rightKey, alt}},
    Definition {"maximum", "Maximum value", {K::homeKey, alt}},
    Definition {"minimum", "Minimum value", {K::endKey, alt}},
    Definition {"largeUp", "Increase value (large)", {K::pageUpKey, alt}},
    Definition {"largeDown", "Decrease value (large)", {K::pageDownKey, alt}},
    Definition {"first", "First Slot / parameter", {K::homeKey, ctrl}},
    Definition {"last", "Last Slot / parameter", {K::endKey, ctrl}},
    Definition {"activeUp", "Previous active automation in column", {K::upKey, shift}},
    Definition {"activeDown", "Next active automation in column", {K::downKey, shift}},
    Definition {"activeLeft", "Previous active automation column", {K::leftKey, shift}},
    Definition {"activeRight", "Next active automation column", {K::rightKey, shift}}
};
inline Chord fromKey (const K& key)
{
    int code = key.getKeyCode();
    int mods = key.getModifiers().getRawFlags() & modifierMask;
    if (!(code >= K::F1Key && code <= K::F12Key) && code >= 'a' && code <= 'z') code -= 'a' - 'A';
    return {code, mods};
}
inline K toKey (Chord chord)
{
    auto character = chord.code >= K::F1Key && chord.code <= K::F12Key ? 0
                   : chord.code >= 'A' && chord.code <= 'Z' ? chord.code + 'a' - 'A'
                   : chord.code >= 32 && chord.code <= 126 ? chord.code : 0;
    return K (chord.code, juce::ModifierKeys (chord.mods), static_cast<juce::juce_wchar> (character));
}
inline juce::String name (Chord chord) { return chord == disabledChord ? juce::String ("Disabled") : toKey (chord).getTextDescription(); }
inline int indexOf (const char* id)
{
    for (size_t i = 0; i < definitions.size(); ++i)
        if (juce::String (definitions[i].id) == id) return static_cast<int> (i);
    return -1;
}
inline bool isFunctionKey (int code) { return code >= K::F1Key && code <= K::F12Key; }
inline bool assignable (Chord chord)
{
    if (chord == disabledChord) return true;
    if ((chord.mods & ~modifierMask) != 0) return false;
    // The existing command defaults are valid, including the few reserved navigation chords.
    for (const auto& entry : definitions) if (chord == entry.original) return true;
    if (chord.code == K::F4Key && (chord.mods & alt)) return false;
    if (isFunctionKey (chord.code)) return true;
    const bool letter = chord.code >= 'A' && chord.code <= 'Z';
    const bool digit = chord.code >= '0' && chord.code <= '9';
    if (!(letter || digit) || !(chord.mods & (alt | ctrl | command))) return false;
    // Protect the direct section-initial family and ordinary native text editing.
    if ((chord.mods == ctrl || chord.mods == command) && letter
        && juce::String ("ACVXYZ").containsChar (static_cast<juce::juce_wchar> (chord.code))) return false;
    return true;
}
class Settings
{
public:
    Settings() { reset(); }
    void reset() { for (size_t i = 0; i < values.size(); ++i) values[i] = definitions[i].original; }
    Chord get (int row) const { return values[static_cast<size_t> (row)]; }
    Chord get (const char* id) const { const auto row = indexOf (id); return row >= 0 ? get (row) : Chord {}; }
    juce::String hint (const char* id) const
    {
        const auto chord = get (id);
        return chord == disabledChord ? juce::String {} : name (chord);
    }
    int assigned (Chord chord) const
    {
        if (chord == disabledChord) return -1;
        for (size_t i = 0; i < values.size(); ++i) if (values[i] == chord) return static_cast<int> (i);
        return -1;
    }
    int original (Chord chord) const
    {
        for (size_t i = 0; i < definitions.size(); ++i)
            if (definitions[i].original == chord) return static_cast<int> (i);
        return -1;
    }
    juce::String change (int row, Chord chord)
    {
        if (! juce::isPositiveAndBelow (row, static_cast<int> (values.size()))) return "Select a command first";
        if (! assignable (chord)) return "Reserved or unsupported shortcut";
        if (chord.mods == 0 && !isFunctionKey(chord.code) && chord != disabledChord && chord != definitions[size_t(row)].original) return "Reserved navigation key";
        const int conflict = assigned (chord);
        if (conflict >= 0 && conflict != row)
            return "Shortcut already used by " + juce::String (definitions[static_cast<size_t> (conflict)].name);
        values[static_cast<size_t> (row)] = chord;
        return {};
    }
    static juce::File file()
    {
        return juce::File::getSpecialLocation (juce::File::userApplicationDataDirectory)
            .getChildFile ("Lo-lo78").getChildFile ("LSampler-24").getChildFile ("shortcuts.xml");
    }
    static Settings load (const juce::File& location = file())
    {
        Settings result;
        auto xml = juce::XmlDocument::parse (location);
        if (xml == nullptr || ! xml->hasTagName ("SHORTCUTS")) return result;
        for (auto* child = xml->getFirstChildElement(); child != nullptr; child = child->getNextElement())
        {
            if (! child->hasTagName ("KEY")) continue;
            const int row = indexOf (child->getStringAttribute ("id").toRawUTF8());
            if (row < 0) continue;
            if (! child->hasAttribute ("code") || ! child->hasAttribute ("mods")) return Settings {};
            const Chord chord {child->getIntAttribute ("code"), child->getIntAttribute ("mods")};
            if (! assignable (chord)) return Settings {};
            result.values[static_cast<size_t> (row)] = chord;
        }
        // Validate the completed snapshot, so swapped keys load correctly.
        for (size_t i = 0; i < result.values.size(); ++i)
            for (size_t j = i + 1; j < result.values.size(); ++j)
                if (result.values[i] == result.values[j] && result.values[i] != disabledChord) return Settings {};
        return result;
    }
    bool save (const juce::File& destination = file()) const
    {
        juce::XmlElement xml ("SHORTCUTS");
        for (size_t i = 0; i < values.size(); ++i)
        {
            auto* child = xml.createNewChildElement ("KEY");
            child->setAttribute ("id", definitions[i].id);
            child->setAttribute ("code", values[i].code);
            child->setAttribute ("mods", values[i].mods);
        }
        if (destination.getParentDirectory().createDirectory().failed()) return false;
        return destination.replaceWithText (xml.toString());
    }
    bool translate (const K& input, K& output) const
    {
        const auto chord = fromKey(input);
        const auto row = assigned(chord);
        if (row >= 0) { const auto originalChord = definitions[size_t(row)].original; output = originalChord == chord ? input : toKey(originalChord); return true; }
        if (original(chord) >= 0) return false;
        // Legacy shifted aliases for contextual commands are not separate bindings.
        if (chord.mods == (alt | shift) && (chord.code == 'V' || chord.code == 'R' || chord.code == 'C' || chord.code == 'X')) return false;
        return true;
    }
private:
    std::array<Chord, definitions.size()> values {};
};
}

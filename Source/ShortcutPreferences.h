// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <juce_gui_basics/juce_gui_basics.h>
#include <array>
#include "MidiCommandRouter.h"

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
    Definition {"previousPage", "Previous category at first parameter", {K::tabKey, ctrl | shift}},
    Definition {"nextPage", "Next category at first parameter", {K::tabKey, ctrl}},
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
    Definition {"activeRight", "Next active automation column", {K::rightKey, shift}},
    Definition {"editShortcuts", "Edit Shortcuts", {0, 0}},
    Definition {"page0", "Page: Slot", {0, 0}},
    Definition {"page1", "Page: Mapping", {0, 0}},
    Definition {"page2", "Page: Sample Window", {0, 0}},
    Definition {"page3", "Page: Audio Sculpt", {0, 0}},
    Definition {"page4", "Page: Machine", {0, 0}},
    Definition {"page5", "Page: Envelope", {0, 0}},
    Definition {"page6", "Page: Low pass filter", {0, 0}},
    Definition {"page7", "Page: High pass filter", {0, 0}},
    Definition {"page8", "Page: LFO 1", {0, 0}},
    Definition {"page9", "Page: LFO 2", {0, 0}},
    Definition {"page10", "Page: Loops", {0, 0}},
    Definition {"page11", "Page: Drive", {0, 0}},
    Definition {"page12", "Page: Dynamics", {0, 0}},
    Definition {"page13", "Page: Gate", {0, 0}},
    Definition {"page14", "Page: Ring and degrade", {0, 0}},
    Definition {"page15", "Page: Bank Sends", {0, 0}},
    Definition {"page16", "Page: Bank FX Sends", {0, 0}},
    Definition {"page17", "Page: Output", {0, 0}},
    Definition {"fxPage0", "Page: FX Master", {0, 0}},
    Definition {"fxPage1", "Page: Chorus", {0, 0}},
    Definition {"fxPage2", "Page: Dual Delay", {0, 0}},
    Definition {"fxPage3", "Page: Reverb", {0, 0}},
    Definition {"sliceGlobals", "Global Slice Settings", {K::F1Key, 0}},
    Definition {"sliceSteps", "Slice Sequencer", {K::F2Key, 0}},
    Definition {"sliceBoundaries", "Slice Boundaries", {K::F3Key, 0}},
    Definition {"sliceHelp", "Slice Help", {K::F4Key, 0}},
    Definition {"sliceClose", "Close Slice / leave Value", {K::escapeKey, 0}},
    Definition {"sliceNext", "Next page / numeric edit", {K::tabKey, 0}},
    Definition {"slicePrev", "Previous page / return to grid", {K::tabKey, shift}},
    Definition {"sliceEnter", "Enter / leave Value", {K::returnKey, 0}},
    Definition {"sliceReset", "Reset parameter", {K::backspaceKey, 0}},
    Definition {"sliceUndo", "Undo", {'Z', ctrl}},
    Definition {"sliceRedo", "Redo", {'Y', ctrl}},
    Definition {"sliceCopy", "Copy steps", {'C', ctrl}},
    Definition {"slicePaste", "Paste steps", {'V', ctrl}},
    Definition {"sliceClear", "Clear selection", {K::deleteKey, ctrl}},
    Definition {"slicePreview", "Preview / stop", {K::spaceKey, 0}},
    Definition {"sliceSelect", "Toggle step selection", {K::spaceKey, shift}},
    Definition {"slicePreviewStep", "Preview step", {K::spaceKey, ctrl}},
    Definition {"slicePreviewAlt", "Preview slot", {K::spaceKey, alt}},
    Definition {"sliceZero", "Boundary Zero Crossing", {'Z', 0}},
    Definition {"sliceFX", "Master FX", {'F', alt}},
    Definition {"sliceAuto", "Toggle automation", {'A', ctrl | shift}},
    Definition {"sliceKillAuto", "Deactivate all automations", {'A', alt | shift}},
    Definition {"sliceUp", "Navigate / Value Up", {K::upKey, 0}},
    Definition {"sliceAltUp", "Adjust Up", {K::upKey, alt}},
    Definition {"sliceDown", "Navigate / Value Down", {K::downKey, 0}},
    Definition {"sliceAltDown", "Adjust Down", {K::downKey, alt}},
    Definition {"sliceLeft", "Navigate / Value Left", {K::leftKey, 0}},
    Definition {"sliceAltLeft", "Adjust Left", {K::leftKey, alt}},
    Definition {"sliceRight", "Navigate / Value Right", {K::rightKey, 0}},
    Definition {"sliceAltRight", "Adjust Right", {K::rightKey, alt}},
    Definition {"sliceHome", "Navigate / Value Home", {K::homeKey, 0}},
    Definition {"sliceAltHome", "Adjust Home", {K::homeKey, alt}},
    Definition {"sliceEnd", "Navigate / Value End", {K::endKey, 0}},
    Definition {"sliceAltEnd", "Adjust End", {K::endKey, alt}},
    Definition {"slicePageUp", "Navigate / Value Page Up", {K::pageUpKey, 0}},
    Definition {"sliceAltPageUp", "Adjust Page Up", {K::pageUpKey, alt}},
    Definition {"slicePageDown", "Navigate / Value Page Down", {K::pageDownKey, 0}},
    Definition {"sliceAltPageDown", "Adjust Page Down", {K::pageDownKey, alt}},
    Definition {"sliceRangeUp", "Extend selection Up", {K::upKey, shift}},
    Definition {"sliceRangeDown", "Extend selection Down", {K::downKey, shift}},
    Definition {"sliceRangePageUp", "Extend selection PageUp", {K::pageUpKey, shift}},
    Definition {"sliceRangePageDown", "Extend selection PageDown", {K::pageDownKey, shift}},
    Definition {"sliceRangeHome", "Extend selection Home", {K::homeKey, shift}},
    Definition {"sliceRangeEnd", "Extend selection End", {K::endKey, shift}}
};
inline constexpr int generalCount = 75;
inline constexpr int sliceCount = 44;
inline constexpr const char* pageNames[] = {"Slot", "Mapping", "Sample Window", "Audio Sculpt", "Machine", "Envelope", "Low pass filter", "High pass filter", "LFO 1", "LFO 2", "Loops", "Drive", "Dynamics", "Gate", "Ring and degrade", "Bank Sends", "Bank FX Sends", "Output"};
inline constexpr const char* fxPageNames[] = {"FX", "Chorus", "Dual Delay", "Reverb"};
static_assert(definitions.size() == generalCount + sliceCount);
inline Chord fromKey (const K& key)
{
    int code = key.getKeyCode();
    int mods = key.getModifiers().getRawFlags() & modifierMask;
    if (!(code >= K::F1Key && code <= K::F12Key) && code >= 'a' && code <= 'z') code -= 'a' - 'A';
    return {code, mods};
}
// JUCE aliases Command to Ctrl on Windows/Linux. Compare the exact
// chord instead of requiring Ctrl down and Command up simultaneously.
inline bool isPageNavigationKey (const K& key) noexcept
{
    const auto chord = fromKey(key);
    return chord == Chord{K::tabKey, ctrl} || chord == Chord{K::tabKey, ctrl | shift};
}
inline bool hasIndependentCommand (juce::ModifierKeys mods) noexcept
{
    return (mods.getRawFlags() & (command & ~ctrl)) != 0;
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
    if (chord.code == K::F4Key && (chord.mods & alt)) return false;
    // Existing defaults (including native navigation) are valid.
    for (const auto& entry : definitions) if (chord == entry.original) return true;
    if (isFunctionKey (chord.code)) return true;
    const bool letter = chord.code >= 'A' && chord.code <= 'Z';
    const bool digit = chord.code >= '0' && chord.code <= '9';
    if (!(chord.mods & (alt | ctrl | command))) return false;
    if (!(letter || digit) && chord.code != K::tabKey && chord.code != K::returnKey && chord.code != K::escapeKey && chord.code != K::spaceKey && chord.code != K::backspaceKey && chord.code != K::deleteKey && chord.code != K::upKey && chord.code != K::downKey && chord.code != K::leftKey && chord.code != K::rightKey && chord.code != K::homeKey && chord.code != K::endKey && chord.code != K::pageUpKey && chord.code != K::pageDownKey) return false;
    // Native text editing is protected in the editor dispatch, not here.
    return true;
}
using MidiBinding = midiCommands::Binding;
inline juce::String midiName (MidiBinding b)
{
    using namespace midiCommands;
    if (b.kind == none) return "Unassigned";
    juce::String result = "Ch " + juce::String (static_cast<int> (b.channel + 1)) + ", ";
    switch (b.kind) {
        case noteOn: result += "Note On "; break;
        case noteOff: result += "Note Off "; break;
        case cc: result += "CC "; break;
        case program: result += "Program "; break;
        case bend: result += "Pitch Bend"; break;
        case pressure: result += "Channel Aftertouch"; break;
        case polyPressure: result += "Poly Aftertouch "; break;
        default: return "Unassigned";
    }
    if (b.kind != bend && b.kind != pressure) result += juce::String (static_cast<int> (b.number));
    if (continuous (b.kind)) {
        constexpr const char* modes[] = {"Trigger", "Increment", "Decrement", "Release"};
        result += ", " + juce::String (modes[b.mode]);
    }
    result += b.consume ? ", Consume" : ", Pass through";
    return result;
}
using MidiRouter = midiCommands::Router<definitions.size()>;
class Settings
{
public:
    Settings() { reset(); }
    void reset() { for (size_t i = 0; i < values.size(); ++i) values[i] = definitions[i].original; midiValues.fill(MidiBinding{}); }
    MidiBinding getMidi (int row) const { return midiValues[static_cast<size_t> (row)]; }
    bool hasMidiBindings() const { for (const auto& b : midiValues) if (b.kind != midiCommands::none) return true; return false; }
    juce::String changeMidi (int row, MidiBinding binding)
    {
        if (! juce::isPositiveAndBelow (row, static_cast<int> (values.size())) || !midiCommands::valid (binding)) return "Invalid MIDI assignment";
        const bool slice = row >= generalCount;
        for (size_t i = 0; i < midiValues.size(); ++i)
            if (static_cast<int> (i) != row && (i >= generalCount) == slice && midiCommands::conflicts (midiValues[i], binding))
                return "MIDI already used by " + juce::String (definitions[i].name);
        midiValues[static_cast<size_t> (row)] = binding;
        return {};
    }
    void publishMidi (MidiRouter& router) const
    {
        std::array<unsigned, definitions.size()> scopes {};
        for (size_t i = 0; i < scopes.size(); ++i) scopes[i] = i < generalCount ? 1u : 2u;
        router.configure (midiValues, scopes);
    }
    Chord get (int row) const { return values[static_cast<size_t> (row)]; }
    Chord get (const char* id) const { const auto row = indexOf (id); return row >= 0 ? get (row) : Chord {}; }
    juce::String hint (const char* id) const
    {
        const int row=indexOf(id);
        if(row<0) return {};
        const auto chord=get(row);
        auto result=chord==disabledChord ? juce::String{} : name(chord);
        const auto midi=getMidi(row);
        if(midi.kind!=midiCommands::none) { if(result.isNotEmpty()) result+=", "; result+="MIDI: "+midiName(midi); }
        return result;
    }
    int assigned (Chord chord, bool slice = false) const
    {
        if (chord == disabledChord) return -1;
        for (size_t i = slice ? generalCount : 0; i < (slice ? values.size() : size_t(generalCount)); ++i) if (values[i] == chord) return static_cast<int> (i);
        return -1;
    }
    int original (Chord chord, bool slice = false) const
    {
        if (chord == disabledChord) return -1;
        for (size_t i = slice ? generalCount : 0; i < (slice ? definitions.size() : size_t(generalCount)); ++i)
            if (definitions[i].original == chord) return static_cast<int> (i);
        return -1;
    }
    juce::String change (int row, Chord chord)
    {
        if (! juce::isPositiveAndBelow (row, static_cast<int> (values.size()))) return "Select a command first";
        if (! assignable (chord)) return "Reserved or unsupported shortcut";
        if (chord.mods == 0 && !isFunctionKey(chord.code) && chord != disabledChord && chord != definitions[size_t(row)].original
            && (row < generalCount || original(chord,true)<0 || chord.code=='Z')) return "Reserved navigation key";
        if (row < generalCount && chord.mods == shift && (chord.code==K::tabKey || chord.code==K::spaceKey)) return "Reserved navigation key";
        if (row == indexOf("sliceClose") && chord == disabledChord) return "Keep a Slice exit shortcut";
        const int conflict = assigned (chord, row >= generalCount);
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
        std::array<bool,definitions.size()> explicitRows {};
        auto xml = juce::XmlDocument::parse (location);
        if (xml == nullptr || ! xml->hasTagName ("SHORTCUTS")) return result;
        for (auto* child = xml->getFirstChildElement(); child != nullptr; child = child->getNextElement())
        {
            if (child->hasTagName ("MIDI"))
            {
                const auto row = indexOf (child->getStringAttribute ("id").toRawUTF8());
                if (row >= 0)
                {
                    const MidiBinding b {static_cast<unsigned> (child->getIntAttribute ("kind")),
                        static_cast<unsigned> (child->getIntAttribute ("channel")), static_cast<unsigned> (child->getIntAttribute ("number")),
                        static_cast<unsigned> (child->getIntAttribute ("mode")), child->getBoolAttribute ("consume")};
                    if (midiCommands::valid (b)) (void) result.changeMidi (row, b);
                }
                continue;
            }
            if (! child->hasTagName ("KEY")) continue;
            const int row = indexOf (child->getStringAttribute ("id").toRawUTF8());
            if (row < 0) continue;
            if (! child->hasAttribute ("code") || ! child->hasAttribute ("mods")) return Settings {};
            Chord chord {child->getIntAttribute ("code"), child->getIntAttribute ("mods")};
            if (row == indexOf("previousPage") && chord == Chord{K::leftKey, alt | shift}) chord = definitions[size_t(row)].original;
            if (row == indexOf("nextPage") && chord == Chord{K::rightKey, alt | shift}) chord = definitions[size_t(row)].original;
            if (! assignable (chord)) return Settings {};
            result.values[static_cast<size_t> (row)] = chord; explicitRows[size_t(row)]=true;
        }
        // Validate the completed snapshot, so swapped keys load correctly.
        for (size_t i = 0; i < result.values.size(); ++i)
            for (size_t j = i + 1; j < result.values.size(); ++j)
                if ((i < generalCount) == (j < generalCount) && result.values[i] == result.values[j] && result.values[i] != disabledChord) {
                    if (explicitRows[i] && !explicitRows[j]) result.values[j]=disabledChord;
                    else if (!explicitRows[i] && explicitRows[j]) result.values[i]=disabledChord;
                    else return Settings {};
                }
        return result.get("sliceClose") == disabledChord ? Settings{} : result;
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
            const auto b = midiValues[i];
            if (b.kind != midiCommands::none)
            {
                auto* m = xml.createNewChildElement ("MIDI");
                m->setAttribute ("id", definitions[i].id);
                m->setAttribute ("kind", static_cast<int> (b.kind));
                m->setAttribute ("channel", static_cast<int> (b.channel));
                m->setAttribute ("number", static_cast<int> (b.number));
                m->setAttribute ("mode", static_cast<int> (b.mode));
                m->setAttribute ("consume", b.consume ? 1 : 0);
            }
        }
        if (destination.getParentDirectory().createDirectory().failed()) return false;
        return destination.replaceWithText (xml.toString());
    }
    bool translate (const K& input, K& output, bool slice = false) const
    {
        const auto chord = fromKey(input);
        const auto row = assigned(chord, slice);
        if (row >= 0) { const auto originalChord = definitions[size_t(row)].original; output = originalChord == chord ? input : toKey(originalChord); return true; }
        if (original(chord, slice) >= 0) return false;
        if (!slice && chord.mods==(alt|shift) && (chord.code==K::leftKey || chord.code==K::rightKey)) return false;
        // Legacy shifted aliases for contextual commands are not separate bindings.
        if (!slice && chord.mods == (alt | shift) && (chord.code == 'V' || chord.code == 'R' || chord.code == 'C' || chord.code == 'X')) return false;
        return true;
    }
private:
    std::array<Chord, definitions.size()> values {};
    std::array<MidiBinding, definitions.size()> midiValues {};
};
}

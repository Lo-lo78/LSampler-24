#include "../Source/ShortcutPreferences.h"
#include <iostream>
int main() {
    juce::ScopedJuceInitialiser_GUI gui;
    using namespace lsampler::shortcuts;
    Settings s; int errors=0;
    auto check=[&](bool ok){if(!ok)++errors;};
    check(definitions.size()==119);
    for (size_t i=0;i<definitions.size();++i) {
        if (definitions[i].original != disabledChord) {
            check(s.assigned(definitions[i].original,i>=generalCount)==int(i));
            check(fromKey(toKey(definitions[i].original))==definitions[i].original);
        }
    }
    const int row=indexOf("macro"), value=indexOf("valuePaste"), theme=indexOf("theme");
    check(s.get(row)==Chord{'K',alt});
    check(s.change(theme,{'K',alt}).isNotEmpty());
    check(s.change(row,{'J',alt}).isEmpty());
    K out=toKey({'J',alt});
    check(s.translate(out,out) && fromKey(out)==Chord{'K',alt});
    check(!s.translate(toKey({'K',alt}),out));
    check(s.change(value,disabledChord).isEmpty());
    check(s.hint("valuePaste").isEmpty());
    check(!s.translate(toKey({'V',alt}),out));
    check(s.change(theme,{K::F4Key,0}).isEmpty());
    check(s.translate(toKey({K::F4Key,0}),out) && fromKey(out)==Chord{'K',ctrl|alt});
    check(s.get("page0")==disabledChord && s.get("fxPage3")==disabledChord && s.get("editShortcuts")==disabledChord);
    check(s.get("nextPage")==Chord{K::tabKey,ctrl});
    check(s.get("previousPage")==Chord{K::tabKey,ctrl|shift});
    // TEST193: On Windows/Linux Command aliases Ctrl; the page predicate
    // must accept exact Ctrl+Tab regardless of that alias.
    check(isPageNavigationKey(toKey({K::tabKey,ctrl})));
    check(isPageNavigationKey(toKey({K::tabKey,ctrl|shift})));
    check(!isPageNavigationKey(toKey({K::tabKey,0})));
    check(!isPageNavigationKey(toKey({K::tabKey,shift})));
    check(!isPageNavigationKey(toKey({K::tabKey,ctrl|alt})));
    check(!hasIndependentCommand(juce::ModifierKeys(ctrl)));
    if constexpr (command != ctrl) {
        check(hasIndependentCommand(juce::ModifierKeys(command)));
        check(!isPageNavigationKey(toKey({K::tabKey,ctrl|command})));
    }
    Settings navigation;
    check(navigation.translate(toKey({K::tabKey,ctrl}),out) && isPageNavigationKey(out));
    check(navigation.change(indexOf("nextPage"),{K::F6Key,0}).isEmpty());
    check(navigation.translate(toKey({K::F6Key,0}),out) && isPageNavigationKey(out));
    check(!navigation.translate(toKey({K::tabKey,ctrl}),out));
    check(navigation.change(indexOf("previousPage"),disabledChord).isEmpty());
    check(!navigation.translate(toKey({K::tabKey,ctrl|shift}),out));
    check(s.change(indexOf("copy"),{'C',ctrl}).isEmpty());
    check(s.assigned({'C',ctrl},true)==indexOf("sliceCopy"));
    check(s.change(indexOf("page0"),{'O',ctrl}).isEmpty());
    check(s.changeMidi(indexOf("page0"),{lsampler::midiCommands::noteOn,15,60,lsampler::midiCommands::trigger,true}).isEmpty());
    auto file=juce::File::getSpecialLocation(juce::File::tempDirectory).getNonexistentChildFile("lsampler-shortcuts-test",".xml");
    check(s.save(file)); auto loaded=Settings::load(file); file.deleteFile();
    check(loaded.get(row)==Chord{'J',alt}); check(loaded.get(value)==disabledChord); check(loaded.get(theme)==Chord{K::F4Key,0});
    check(loaded.get("page0")==Chord{'O',ctrl});
    check(loaded.getMidi(indexOf("page0")).kind==lsampler::midiCommands::noteOn);
    loaded.reset(); check(loaded.get(row)==Chord{'K',alt});
    std::cout << "Shortcut test failures: " << errors << "\n";
    return errors!=0;
}

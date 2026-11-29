#include "../Source/ShortcutPreferences.h"
#include <iostream>
int main() {
    juce::ScopedJuceInitialiser_GUI gui;
    using namespace lsampler::shortcuts;
    Settings s; int errors=0;
    auto check=[&](bool ok){if(!ok)++errors;};
    check(definitions.size()==52);
    for (size_t i=0;i<definitions.size();++i) {
        check(s.assigned(definitions[i].original)==int(i));
        check(fromKey(toKey(definitions[i].original))==definitions[i].original);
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
    auto file=juce::File::getSpecialLocation(juce::File::tempDirectory).getNonexistentChildFile("lsampler-shortcuts-test",".xml");
    check(s.save(file)); auto loaded=Settings::load(file); file.deleteFile();
    check(loaded.get(row)==Chord{'J',alt}); check(loaded.get(value)==disabledChord); check(loaded.get(theme)==Chord{K::F4Key,0});
    loaded.reset(); check(loaded.get(row)==Chord{'K',alt});
    std::cout << "Shortcut test failures: " << errors << "\n";
    return errors!=0;
}

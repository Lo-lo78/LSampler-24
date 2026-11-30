from pathlib import Path
import re
r=Path(__file__).resolve().parents[1]
read=lambda n:(r/n).read_text(encoding='utf-8')
p=read('Source/ShortcutPreferences.h'); c=read('Source/PluginEditor.cpp'); f=read('Source/FXPanel.h'); e=read('Source/ShortcutEditorPanel.h')
rows=re.findall(r'Definition \{"([^"]+)", "[^"]+", \{([^}]+)\}\}',p)
assert len(rows)==119 and len(set(k for k,v in rows))==119
for group in (rows[:75],rows[75:]):
    assigned=[v for k,v in group if v!='0, 0']; assert len(assigned)==len(set(assigned))
assert all(v=='0, 0' for k,v in rows if k.startswith(('page','fxPage')) or k=='editShortcuts')
assert dict(rows)['nextPage']=='K::tabKey, ctrl' and dict(rows)['previousPage']=='K::tabKey, ctrl | shift'
assert 'keyboard-themes.xml' in c and 'shortcuts.xml' in p
assert 'parameterSelector.shortcutHint = shortcutSettings.hint("grid")' in c
assert 'parameterValue.shortcutHint = shortcutSettings.hint("valuePaste")' in c
assert 'focusParameterActionButton(editShortcutsButton)' in c
assert 'navigateList (chord)' in e and 'disableSelected()' in e and 'updateCurrentRowAccessibility' in e
assert 'onTranslateShortcut(input,k)' in f and 'blockTarget(pos' in f
assert 'keyTarget(current,offset,count)' in c and 'blockTarget(current' in c
assert 'keyboardPageThemes.contains(themeKey())' in c and 'keyboardPageThemes.joinIntoString' in c
assert 'onEditShortcuts' in f and 'shortcutEditor.onSave' in c
assert 'publishMidi' in p and 'drainMidiShortcuts' in c and 'dispatchOriginalKey' in read('Source/SliceEditor.cpp')
assert 'choosePosition(code==juce::KeyPress::homeKey ? 0 : visibleCount-1)' in f
print('PASS: 75 General and 44 Slice assignments; per-page theme, FX navigation, MIDI and editor integration')

# TEST193: all page handlers use the exact chord (Command aliases Ctrl on Windows).
assert 'chord == Chord{K::tabKey, ctrl} || chord == Chord{K::tabKey, ctrl | shift}' in p
assert c.count('lsampler::shortcuts::isPageNavigationKey(key)') == 4
assert 'lsampler::shortcuts::isPageNavigationKey(k)' in f
assert 'command & ~ctrl' in p
assert 'mods.isCtrlDown() && !mods.isAltDown() && !mods.isShiftDown() && !lsampler::shortcuts::hasIndependentCommand(mods)' in f
print('PASS TEST193: exact page chords and independent Command modifier')

from pathlib import Path
import re
r=Path(__file__).resolve().parents[1]
read=lambda n:(r/n).read_text(encoding="utf-8")
p=read("Source/ShortcutPreferences.h"); h=read("Source/PluginEditor.h"); c=read("Source/PluginEditor.cpp"); f=read("Source/FXPanel.h"); e=read("Source/ShortcutEditorPanel.h")
rows=re.findall(r'Definition \{"([^"]+)", "[^"]+", \{([^}]+)\}\}',p)
assert len(rows)==52 and len(set(k for k,v in rows))==52 and len(set(v for k,v in rows))==52
assert 'Definition {"macro", "Bank Macro"' in p
assert 'if (original(chord) >= 0) return false;' in p
assert 'keyboard-themes.xml' in c and 'shortcuts.xml' in p
assert 'parameterSelector.shortcutHint = shortcutSettings.hint("grid")' in c
assert 'parameterValue.shortcutHint = shortcutSettings.hint("valuePaste")' in c
assert 'focusParameterActionButton(editShortcutsButton)' in c
assert 'navigateList (chord)' in e and 'disableSelected()' in e
assert 'onTranslateShortcut(input,k)' in f and 'blockTarget(pos' in f
assert 'keyTarget(current,offset,count)' in c and 'blockTarget(current' in c
assert 'bankMacroOpen ? 1 : globalOpen ? 2 : 0' in h
assert 'keyboardThemes[3]' in c
assert 'onEditShortcuts' in f and 'shortcutEditor.onSave' in c
print('PASS: 52 unique assignments, four theme contexts, editor and remapping integration')

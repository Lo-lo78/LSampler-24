# LSampler-24 0.99.31 TEST193

Fix page navigation on Windows/Linux: JUCE's Command modifier aliases Ctrl on these platforms. Match the exact Ctrl+Tab / Ctrl+Shift+Tab chords in the main parameter, Bank Macro and Master FX handlers. Preserve remapping, MIDI commands and the ordinary Tab cycle. The Global surface still has a single page.

Fix the same contradictory modifier check in Master FX Ctrl+Home/End, Ctrl+S / Ctrl+Shift+S save aliases and Properties Ctrl+Up/Down. Native numeric text entry remains unchanged.

No DSP, processor, presets, VST3 parameter IDs or shortcut file format changes. Added JUCE shortcut regression checks for Ctrl+Tab, Ctrl+Shift+Tab, plain Tab, remapped and disabled page shortcuts.

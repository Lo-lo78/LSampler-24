#include "SliceEditor.h"
#include "ParameterSearchKey.h"
#include "ScreenReaderAnnouncer.h"
using namespace lsampler;
namespace {
constexpr std::array<int,5> sliceStepWidths {1,5,10,15,20};
constexpr int slicePageStep = 40;
class LiveSliceAccessibility final : public juce::AccessibilityHandler {
public:
    LiveSliceAccessibility(juce::Component& owner,std::function<juce::String()> reader)
        : AccessibilityHandler(owner,juce::AccessibilityRole::list), read(std::move(reader)) {}
    juce::String getTitle() const override {return read();}
private:
    std::function<juce::String()> read;
};
}
SliceEditor::SliceEditor(LSampler24AudioProcessor& p,int s,bool sequencer):processor(p),slot(s) {
    page=sequencer?Page::steps:Page::globals;
    currentEdit.compact=true;
    addAndMakeVisible(waveform);addAndMakeVisible(overview);addAndMakeVisible(currentEdit);
    refreshVisuals();
    setWantsKeyboardFocus(true);setFocusContainerType(FocusContainerType::keyboardFocusContainer);
    setOpaque(true);addChildComponent(number);number.setInputRestrictions(32,"-0123456789.");
    number.setTitle("Value");number.setMultiLine(false);
    number.disableAllAutomations = [this] {
        if (onDisableAllAutomations) onDisableAllAutomations(&number);
    };
    number.finish=[this](bool accept) {
        const auto text=number.getText().trim();
        number.setVisible(false);numeric=false;valueMode=false;grabKeyboardFocus();
        if(accept&&text.isNotEmpty()&&text!="-"&&text!="."&&text!="-.")setValue(text.getDoubleValue());
        else speak();
    };
}
SliceEditor::~SliceEditor(){processor.stopSlicePreview();}
std::unique_ptr<juce::AccessibilityHandler> SliceEditor::createAccessibilityHandler() {
    return std::make_unique<LiveSliceAccessibility>(*this,[this] {return valueMode ? "Value. " + currentLine() : currentLine();});
}
int SliceEditor::count() const {
    int start=0;double rate=0;return processor.getSliceLayout(slot,start,rate).count;
}
juce::String SliceEditor::currentLine() const {
    const auto state=processor.getSliceState(slot);
    if(page==Page::globals) {
        const auto& d=sliceGlobals[size_t(global)];return juce::String(d.name)+", "+sliceValueText(d,state.globals[size_t(global)])
            + (automationActive ? juce::String(", Auto") : juce::String());
    }
    if(page==Page::steps) {
        const auto& d=sliceProperties[size_t(property)];
        return "Step "+juce::String(item+1)+(selected[size_t(item)]?", Selected. ":". ")
            +d.name+", "+sliceValueText(d,state.steps[size_t(item)].values[size_t(property)]);
    }
    int start=0;double rate=0;const auto layout=processor.getSliceLayout(slot,start,rate);
    const int b=juce::jlimit(0,layout.count,item+boundarySide);
    const int frame=start+layout.boundaries[size_t(b)];
    return "Slice "+juce::String(item+1)+". "+(boundarySide==0?"Start":"End")+", "
        +juce::String(frame)+" samples, "+juce::String(1000.0*frame/std::max(1.0,rate),3)+" ms"
        +(b==0||b==layout.count?". Sample window edge":"")+". Zero Crossing "+(state.zeroCrossing?"On":"Off");
}
void SliceEditor::refreshAutomationIndicator()
{
    bool active = false;
    if (page == Page::globals && onHostAutomationEnvelopeState)
    {
        auto* param = processor.getAutomationSliceGlobalParameter(slot, global);
        active = param != nullptr && onHostAutomationEnvelopeState(param) == 1;
    }
    if (active != automationActive)
    {
        automationActive = active;
        line = currentLine();
        setTitle(line);
        setDescription({});
        currentEdit.name = line;
        currentEdit.repaint();
    }
}
void SliceEditor::speak(const juce::String& prefix) {
    refreshAutomationIndicator();
    line=currentLine();setTitle(line);setName({});setDescription({});refreshVisuals();repaint();
    // One speech path only.  Mixing titleChanged with the explicit NVDA
    // announcer caused consecutive overlapping messages on some Slice pages.
    announceToActiveScreenReader(*this,prefix+line);setDescription({});
}
void SliceEditor::announceEntry() {
    refreshAutomationIndicator();
    grabKeyboardFocus();if(auto* h=getAccessibilityHandler())h->grabFocus();
    speak("Slice Edit. Slot "+juce::String(slot+1)+". "+juce::String(count())+" slices. "
        +(page==Page::globals?"Global Slice Settings. ":page==Page::steps?"Slice Sequencer. ":"Boundaries. "));
}
void SliceEditor::refreshVisuals() {
    const auto snapshot=processor.getVisualSlotState(slot);
    const int physical=page==Page::steps?int(snapshot.slice.steps[size_t(item)][SliceP::source])-1:item;
    waveform.update(snapshot,page==Page::globals?-1:physical,page==Page::boundaries?boundarySide:-1);
    overview.state=snapshot.slice;overview.page=page==Page::globals?0:page==Page::steps?1:2;
    overview.current=item;overview.property=property;overview.global=global;overview.selected=selected;overview.repaint();
    currentEdit.category=page==Page::globals?"Global Slice Settings":page==Page::steps?"Slice Sequencer":"Boundaries";
    currentEdit.name=currentLine();currentEdit.value="Slot "+juce::String(slot+1)+" / "+juce::String(count())+" slices";currentEdit.repaint();
}
void SliceEditor::paint(juce::Graphics& g) {
    g.fillAll(rackgui::chassis);rackgui::caption(g,{20,14,getWidth()-40,32},"LSampler-24 / SLICE EDIT");
    g.setColour(rackgui::muted);g.setFont(14.0f);
    g.drawFittedText("F1: Global | F2/F3: Sequencer/Boundaries when Slice Mode = Sequencer | Tab: available pages | Arrows/Home/End: navigate (page 1: 8-row grid) | Alt+Up/Down: value | Alt+PgUp/PgDn: coarse value\nAlt+Left/Right: value step | Alt+Home/End: max/min | Enter: Value | In Value: arrows change value/step, Page Up/Down coarse, Home/End limits, Tab types value\nSpace: normal preview On/Off; F1 parameter edits stay silent; when Off, F2/F3 slice/step navigation and edits auto-audition | F4: help | Escape: close",20,getHeight()-76,getWidth()-40,64,juce::Justification::centredLeft,4);
}
void SliceEditor::resized(){
    waveform.setBounds(20,58,getWidth()-40,260);
    currentEdit.setBounds(20,330,getWidth()-40,94);
    overview.setBounds(20,436,getWidth()-40,getHeight()-524);
    number.setBounds(34,374,getWidth()-68,36);number.toFront(false);
}
void SliceEditor::pushUndo() {
    undo.push_back(processor.getSliceState(slot));if(undo.size()>64)undo.pop_front();redo.clear();
}
void SliceEditor::commit(SliceState& state) {processor.setSliceState(slot,state);auditionEdit();speak();}
void SliceEditor::auditionEdit() {
    // F1 / Global Slice Settings is intentionally silent while editing.
    // Manual preview with Space remains available, but changing global slice
    // parameters must not retrigger the sample. F2/F3 keep their existing
    // automatic slice/step audition behaviour.
    if(page==Page::globals || manualSpacePreviewPlaying)return;

    const int kind=processor.getSlicePreviewKind();
    // Match the final Lua/JSFX F6 behaviour: a running Space preview has
    // priority.  When no full preview is running, navigation and edits give
    // immediate one-shot feedback from the current physical slice/step.
    if(kind==0||kind==2||kind==4)preview(false,true,false);
}
void SliceEditor::setValue(double value) {
    if(page==Page::boundaries)return;
    auto s=processor.getSliceState(slot);
    const auto& d=page==Page::globals?sliceGlobals[size_t(global)]:sliceProperties[size_t(property)];
    value=sliceSanitise(d,value);
    if(page==Page::globals) {
        if(s.globals[size_t(global)]==value)return;
        pushUndo();
        if(global==int(SliceG::division)) {
            s.setDivision(int(value));item=std::min(item,s.division()-1);selected.reset();anchor=-1;
        } else s.globals[size_t(global)]=value;
    } else {
        if(property==int(SliceP::source))value=std::min(value,double(count()));
        bool changed=false;
        for(int i=0;i<count();++i)if((selected.any()?selected[size_t(i)]:i==item)&&s.steps[size_t(i)].values[size_t(property)]!=value)changed=true;
        if(!changed)return;
        pushUndo();
        for(int i=0;i<count();++i)if(selected.any()?selected[size_t(i)]:i==item)s.steps[size_t(i)].values[size_t(property)]=value;
    }
    commit(s);
    if(page!=Page::globals&&!sequencerEnabled())page=Page::globals;
}
void SliceEditor::changeValue(int direction,bool coarse) {
    const int width=sliceStepWidths[size_t(stepWidthIndex)];
    if(page==Page::boundaries) {
        const auto old=processor.getSliceState(slot);
        const int amount=width*(coarse?slicePageStep:1);
        if(processor.moveSliceBoundary(slot,item+boundarySide,direction,amount)) {
            undo.push_back(old);if(undo.size()>64)undo.pop_front();redo.clear();auditionEdit();speak();
        }
        return;
    }
    const auto s=processor.getSliceState(slot);
    const auto& d=page==Page::globals?sliceGlobals[size_t(global)]:sliceProperties[size_t(property)];
    const double value=page==Page::globals?s.globals[size_t(global)]:s.steps[size_t(item)].values[size_t(property)];
    // Fade In/Out have one sentinel position only: -1 = Inherit.  Do not make
    // the user traverse -0.99, -0.98 ... before reaching 0 ms.
    if(page==Page::steps&&(property==int(SliceP::fadeIn)||property==int(SliceP::fadeOut))) {
        if(direction>0&&value<0){setValue(0.0);return;}
        if(direction<0&&value<=0){setValue(-1.0);return;}
    }
    const double multiplier=double(width)*(coarse?double(slicePageStep):1.0);
    setValue(value+direction*d.step*multiplier);
}
void SliceEditor::changeStepWidth(int direction) {
    const int next=juce::jlimit(0,int(sliceStepWidths.size())-1,stepWidthIndex+direction);
    if(next==stepWidthIndex)return;
    stepWidthIndex=next;
    announceToActiveScreenReader(*this,"Step "+juce::String(sliceStepWidths[size_t(stepWidthIndex)]));
    setDescription({});
}
void SliceEditor::setValueBoundary(bool maximum) {
    if(page==Page::boundaries) {
        int start=0;double rate=0;const auto layout=processor.getSliceLayout(slot,start,rate);
        const int b=juce::jlimit(0,layout.count,item+boundarySide);
        if(b<=0||b>=layout.count)return; // fixed Sample Start / End edges
        const int current=layout.boundaries[size_t(b)];
        const int target=maximum?layout.boundaries[size_t(b+1)]-1:layout.boundaries[size_t(b-1)]+1;
        const int delta=target-current;
        if(delta==0)return;
        const auto old=processor.getSliceState(slot);
        if(processor.moveSliceBoundary(slot,b,delta>0?1:-1,std::abs(delta))) {
            undo.push_back(old);if(undo.size()>64)undo.pop_front();redo.clear();auditionEdit();speak();
        }
        return;
    }
    const auto& d=page==Page::globals?sliceGlobals[size_t(global)]:sliceProperties[size_t(property)];
    setValue(maximum?d.max:d.min);
}
void SliceEditor::editNumber() {
    if(page==Page::boundaries){speak("Value. ");return;}
    const auto s=processor.getSliceState(slot);
    const auto& d=page==Page::globals?sliceGlobals[size_t(global)]:sliceProperties[size_t(property)];
    const double value=page==Page::globals?s.globals[size_t(global)]:s.steps[size_t(item)].values[size_t(property)];
    number.setTitle(d.name);number.setText(juce::String(value,d.step==1?0:2),false);
    numeric=true;number.setVisible(true);number.grabKeyboardFocus();number.selectAll();
}
void SliceEditor::moveItem(int target,bool range) {
    target=juce::jlimit(0,std::max(0,count()-1),target);if(target==item)return;
    if(range&&page==Page::steps) {
        if(anchor<0)anchor=item;
        selected.reset();for(int i=std::min(anchor,target);i<=std::max(anchor,target);++i)selected.set(size_t(i));
    } else anchor=-1;
    item=target;
    if(page==Page::steps) {
        // Navigation only moves the preview head.  Never retrigger a running
        // Space preview: the newly selected step becomes the start point only
        // the next time preview is started after being stopped.
        lastPreviewItem=item;
        const int kind=processor.getSlicePreviewKind();
        if(kind==0||kind==2||kind==4) auditionEdit();
    } else auditionEdit();
    speak();
}
void SliceEditor::preview(bool whole,bool slice,bool toggle) {
    // Space is a real Play/Stop transport in ALL Slice pages. Never determine
    // whether Space means Stop from the voice kind or the selected step: a
    // one-shot might have ended already, or the user may have navigated to
    // another step/changed its parameters. Those events must not retrigger.
    if(toggle) {
        if(manualSpacePreviewPlaying) {
            manualSpacePreviewPlaying=false;
            processor.stopSlicePreview();
            announceToActiveScreenReader(*this,"Preview stopped");setDescription({});
            return;
        }
        manualSpacePreviewPlaying=true;
    }
    // F2 retains the normal Slice Mode and starts at the selected step.
    // Auto-audition when manual transport is Off remains separate (kind 2/4).
    const int kind=whole?(page==Page::steps?5:1):slice?(page==Page::boundaries?2:4):page==Page::boundaries?1:3;
    processor.requestSlicePreview(slot,kind,item,false); // explicit Start
    lastPreviewItem=item;
    if(toggle) {
        announceToActiveScreenReader(*this,"Preview started");setDescription({});
    }
}
bool SliceEditor::sequencerEnabled() const {
    const auto state=processor.getSliceState(slot);
    return int(std::lround(state.globals[size_t(SliceG::mode)]))==7;
}
void SliceEditor::setPage(Page next) {
    if(next!=Page::globals&&!sequencerEnabled()) {
        announceToActiveScreenReader(*this,"Slice Sequencer inactive");
        setDescription({});
        return;
    }
    page=next;parameterSearch.reset();item=std::min(item,std::max(0,count()-1));
    speak(page==Page::boundaries?"Boundaries. ":page==Page::globals?"Global Slice Settings. ":"Slice Sequencer. ");
}
void SliceEditor::copy() {
    if(page!=Page::steps)return;
    clipboard.clear();const auto s=processor.getSliceState(slot);
    for(int i=0;i<count();++i)if(selected.any()?selected[size_t(i)]:i==item)clipboard.push_back(s.steps[size_t(i)]);
    speak("Copied "+juce::String(int(clipboard.size()))+" steps. ");
}
void SliceEditor::paste() {
    if(page!=Page::steps||clipboard.empty())return;
    pushUndo();auto s=processor.getSliceState(slot);size_t k=0;
    for(int i=selected.any()?0:item;i<count();++i) {
        if(selected.any()&&!selected[size_t(i)])continue;
        if(!selected.any()&&k>=clipboard.size())break;
        s.steps[size_t(i)]=clipboard[k%clipboard.size()];++k;
    }
    commit(s);
}
void SliceEditor::restore(bool forward) {
    auto& from=forward?redo:undo;auto& to=forward?undo:redo;if(from.empty())return;
    to.push_back(processor.getSliceState(slot));if(to.size()>64)to.pop_front();
    processor.setSliceState(slot,from.back());from.pop_back();
    item=std::min(item,std::max(0,count()-1));selected.reset();anchor=-1;auditionEdit();speak(forward?"Redo. ":"Undo. ");
}
bool SliceEditor::keyPressed(const juce::KeyPress& input) {
    juce::KeyPress k=input;
    if(page!=Page::boundaries && lsampler::shortcuts::fromKey(input)==lsampler::shortcuts::Chord{'Z',0}) return dispatchOriginalKey(input);
    if(onTranslateShortcut && !onTranslateShortcut(input,k)) return true;
    return dispatchOriginalKey(k);
}
bool SliceEditor::dispatchOriginalKey(const juce::KeyPress& k) {
    // Do not glue characters together across Value mode or arrow navigation.
    if (numeric || valueMode || parameterSearchCharacter(k) == 0)
        parameterSearch.reset();
    const auto shortcutMods = k.getModifiers();
    if (shortcutMods.isAltDown() && shortcutMods.isShiftDown()
        && !shortcutMods.isCtrlDown() && !shortcutMods.isCommandDown()
        && (juce::CharacterFunctions::toLowerCase(juce::juce_wchar(k.getKeyCode())) == 'a'
            || juce::CharacterFunctions::toLowerCase(k.getTextCharacter()) == 'a'))
    {
        if (onDisableAllAutomations) onDisableAllAutomations(this);
        return true;
    }
    if(k.getModifiers().isAltDown() && !k.getModifiers().isCtrlDown()
       && !k.getModifiers().isShiftDown() &&
       (juce::CharacterFunctions::toLowerCase(k.getTextCharacter())=='f'
        || juce::CharacterFunctions::toLowerCase(juce::juce_wchar(k.getKeyCode()))=='f')) {
        if(onRequestFX)onRequestFX();
        return true;
    }
    if(numeric)return true;
    const auto mods=k.getModifiers();const int code=k.getKeyCode();
    if (mods.isCtrlDown() && mods.isShiftDown() && !mods.isAltDown()
        && juce::CharacterFunctions::toLowerCase(juce::juce_wchar(code)) == 'a')
    {
        auto* selected = page == Page::globals
            ? processor.getAutomationSliceGlobalParameter(slot, global) : nullptr;
        if (selected != nullptr && onToggleHostAutomationEnvelope && onToggleHostAutomationEnvelope(selected, this))
            return true;
        const auto name = page == Page::globals
            ? processor.touchAutomationSliceGlobalParameter(slot, global)
            : juce::String();
        // Step and boundary edits are sequencer data, not host parameters.
        announceToActiveScreenReader(*this, name.isNotEmpty()
            ? "Direct automation toggle unavailable. Last touched: " + name
            : "No automatable parameter selected");
        setDescription({});
        return true;
    }

    // Match the main parameter grid: Enter opens a real Value mode first.
    // In Value, plain arrows edit the value and Left/Right select the step.
    // Enter or Shift+Tab returns to the parameter/boundary grid; Tab opens
    // numeric typing for F1/F2. F3 uses the same Value navigation directly.
    if(valueMode) {
        // Space is the same Play/Stop transport while editing Value too.
        if(code==juce::KeyPress::spaceKey && !mods.isAltDown() && !mods.isCtrlDown()
            && !mods.isShiftDown() && !mods.isCommandDown()) {
            preview(true,false);
            return true;
        }
        if(code==juce::KeyPress::escapeKey || code==juce::KeyPress::returnKey) {
            valueMode=false;speak();return true;
        }
        if(code==juce::KeyPress::tabKey) {
            if(mods.isShiftDown()) {valueMode=false;speak();}
            else if(page==Page::boundaries) speak("Value. ");
            else editNumber();
            return true;
        }
        if(!mods.isCtrlDown()&&!mods.isAltDown()&&!mods.isCommandDown()) {
            if(code==juce::KeyPress::upKey){changeValue(1,false);return true;}
            if(code==juce::KeyPress::downKey){changeValue(-1,false);return true;}
            if(code==juce::KeyPress::leftKey){changeStepWidth(-1);return true;}
            if(code==juce::KeyPress::rightKey){changeStepWidth(1);return true;}
            if(code==juce::KeyPress::pageUpKey){changeValue(1,true);return true;}
            if(code==juce::KeyPress::pageDownKey){changeValue(-1,true);return true;}
            if(code==juce::KeyPress::homeKey){setValueBoundary(true);return true;}
            if(code==juce::KeyPress::endKey){setValueBoundary(false);return true;}
        }
        return true;
    }

    // getKeyCode, unlike getTextCharacter, remains a letter for Ctrl+C etc.
    const auto c=juce::CharacterFunctions::toLowerCase(juce::juce_wchar(code));
    if(code==juce::KeyPress::escapeKey) {processor.stopSlicePreview();if(onClose)onClose();return true;}
    if(code==juce::KeyPress::F4Key) {
        announceToActiveScreenReader(*this,"Slice Edit. F1 opens Global Slice Settings. F2 and F3 open Slice Sequencer and Boundaries only when Slice Mode is Sequencer. Tab cycles the available pages. Plain arrows, Home and End navigate. Global Slice Settings uses an 8-row grid: Up/Down moves within a column and Left/Right changes column. On parameter pages a letter, number or punctuation character searches forward by parameter initial; Shift plus the same character searches backward. Alt Up and Alt Down change the current value. Alt Page Up and Alt Page Down change it coarsely. Alt Left and Alt Right select the value step. Alt Home sets maximum and Alt End sets minimum. Enter opens Value. In Value, Up and Down change the value, Left and Right choose the step, Page Up and Page Down make coarse changes, Home and End set the limits, Enter returns to the grid, and Tab opens typed value entry on F1 and F2. F3 Boundaries uses the same Value mode for boundary movement. Z toggles boundary Zero Crossing. Space toggles the normal slot preview. F1 Global Slice Settings stays silent while parameters are edited. While Space preview is off, F2 and F3 moving between slices or steps and editing them automatically auditions the current slice or programmed step with its current parameters. Shift Up Down selects a step range. Shift Space toggles selection. Ctrl Delete clears selection. Ctrl C V copies and pastes steps. Ctrl Z Y undo and redo. Backspace resets current parameter. Escape closes and stops preview.");return true;
    }
    if(!mods.isCtrlDown()&&!mods.isAltDown()&&!mods.isShiftDown()&&!mods.isCommandDown()) {
        if(code==juce::KeyPress::F1Key){setPage(Page::globals);return true;}
        if(code==juce::KeyPress::F2Key){setPage(Page::steps);return true;}
        if(code==juce::KeyPress::F3Key){setPage(Page::boundaries);return true;}
    }
    // TEST164: global/step parameters share the incremental Grid search.
    // Global "Slice " is only contextual and remains excluded from matching.
    if(!mods.isCtrlDown()&&!mods.isAltDown()&&!mods.isCommandDown()
       && (page==Page::globals||page==Page::steps)) {
        const auto initial=parameterSearchCharacter(k);
        if(initial!=0) {
            const int total=page==Page::globals?int(sliceGlobals.size()):int(sliceProperties.size());
            int& cursor=page==Page::globals?global:property;
            const int found=parameterSearch.next(static_cast<wchar_t>(initial),cursor,total,
                mods.isShiftDown()?-1:1,juce::Time::getMillisecondCounter(),
                [this](int index) {
                    juce::String name=page==Page::globals?juce::String(sliceGlobals[size_t(index)].name)
                                                         :juce::String(sliceProperties[size_t(index)].name);
                    if(page==Page::globals&&name.startsWithIgnoreCase("Slice "))name=name.substring(6);
                    return std::wstring(name.toWideCharPointer());
                });
            if(found>=0) {cursor=found;speak();}
            return true;
        }
    }
    if(mods.isCtrlDown()&&!mods.isAltDown()) {
        if(c=='z'){restore(false);return true;}if(c=='y'){restore(true);return true;}
        if(c=='c'){copy();return true;}if(c=='v'){paste();return true;}
        if(code==juce::KeyPress::deleteKey){selected.reset();anchor=-1;speak("Selection cleared. ");return true;}
        if(code==juce::KeyPress::spaceKey){preview(false,true);return true;}
        return true;
    }
    if(mods.isAltDown()&&!mods.isCtrlDown()&&!mods.isCommandDown()) {
        if(code==juce::KeyPress::spaceKey){preview(true,false);return true;}
        if(code==juce::KeyPress::upKey){changeValue(1,false);return true;}
        if(code==juce::KeyPress::downKey){changeValue(-1,false);return true;}
        if(code==juce::KeyPress::pageUpKey){changeValue(1,true);return true;}
        if(code==juce::KeyPress::pageDownKey){changeValue(-1,true);return true;}
        if(code==juce::KeyPress::leftKey){changeStepWidth(-1);return true;}
        if(code==juce::KeyPress::rightKey){changeStepWidth(1);return true;}
        if(code==juce::KeyPress::homeKey){setValueBoundary(true);return true;}
        if(code==juce::KeyPress::endKey){setValueBoundary(false);return true;}
        return true;
    }
    if(code==juce::KeyPress::tabKey) {
        if(!sequencerEnabled()) {
            if(page!=Page::globals)setPage(Page::globals);
            return true;
        }
        setPage(Page((int(page)+(mods.isShiftDown()?2:1))%3));return true;
    }
    if(code==juce::KeyPress::spaceKey) {
        if(mods.isShiftDown()&&page==Page::steps){selected.flip(size_t(item));anchor=item;speak();}
        else if(!mods.isShiftDown())preview(true,false); // exactly the normal MIDI-note Slice path
        return true;
    }
    if(c=='z'&&page==Page::boundaries) {
        pushUndo();auto s=processor.getSliceState(slot);s.zeroCrossing=!s.zeroCrossing;commit(s);return true;
    }
    if(code==juce::KeyPress::returnKey){valueMode=true;speak("Value. ");return true;}
    if(code==juce::KeyPress::backspaceKey&&page!=Page::boundaries) {
        const auto& d=page==Page::globals?sliceGlobals[size_t(global)]:sliceProperties[size_t(property)];
        if(page==Page::steps&&property==int(SliceP::source)) {
            pushUndo();auto s=processor.getSliceState(slot);
            for(int i=0;i<count();++i)if(selected.any()?selected[size_t(i)]:i==item)s.steps[size_t(i)][SliceP::source]=i+1;
            commit(s);
        } else setValue(d.initial);
        return true;
    }
    if(code==juce::KeyPress::pageUpKey||code==juce::KeyPress::pageDownKey) {
        // Global Slice Settings (page 1) is a compact 8-row grid.  Page Up/Down changes column while
        // preserving the row when that cell exists.
        const int direction=code==juce::KeyPress::pageDownKey?1:-1;
        if(page==Page::globals) {
            constexpr int rows=8;
            const int total=int(sliceGlobals.size());
            const int next=global+direction*rows;
            if(next>=0&&next<total){global=next;speak();}
        } else moveItem(item+direction*8,mods.isShiftDown());
        return true;
    }
    if(code==juce::KeyPress::leftKey||code==juce::KeyPress::rightKey) {
        const int direction=code==juce::KeyPress::rightKey?1:-1;
        if(page==Page::globals) {
            // 8 rows per column, same exploratory grid logic as the main grid.
            constexpr int rows=8;
            const int total=int(sliceGlobals.size());
            const int next=global+direction*rows;
            if(next>=0&&next<total){global=next;speak();}
        } else {
            int& target=page==Page::steps?property:boundarySide;
            const int next=juce::jlimit(0,page==Page::steps?int(sliceProperties.size())-1:1,target+direction);
            if(next!=target){target=next;speak();}
        }
        return true;
    }
    if(code==juce::KeyPress::upKey||code==juce::KeyPress::downKey||code==juce::KeyPress::homeKey||code==juce::KeyPress::endKey) {
        if(page==Page::globals) {
            constexpr int rows=8;
            const int total=int(sliceGlobals.size());
            const int column=global/rows;
            const int columnStart=column*rows;
            const int columnEnd=std::min(total-1,columnStart+rows-1);
            int next=global;
            if(code==juce::KeyPress::homeKey) next=columnStart;
            else if(code==juce::KeyPress::endKey) next=columnEnd;
            else next=global+(code==juce::KeyPress::downKey?1:-1);
            if(next>=columnStart&&next<=columnEnd&&next!=global){global=next;speak();}
        } else {
            const int target=code==juce::KeyPress::homeKey?0:
                             code==juce::KeyPress::endKey?count()-1:
                             item+(code==juce::KeyPress::downKey?1:-1);
            moveItem(target,mods.isShiftDown());
        }
        return true;
    }
    return true;
}

void SliceEditor::focusLost(FocusChangeType) {
    juce::MessageManager::callAsync([safe=juce::Component::SafePointer<SliceEditor>(this)] {
        if(safe!=nullptr&&!safe->hasKeyboardFocus(true)) {
            safe->manualSpacePreviewPlaying=false;
            safe->processor.stopSlicePreview();
        }
    });
}
void SliceEditor::focusOfChildComponentChanged(FocusChangeType cause) {
    if(!hasKeyboardFocus(true))focusLost(cause);
}

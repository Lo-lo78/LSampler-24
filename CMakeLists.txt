cmake_minimum_required(VERSION 3.22)

project(LSampler24 VERSION 0.99.31 LANGUAGES C CXX)

if(MSVC)
    set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
endif()

include(FetchContent)
set(JUCE_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(JUCE_BUILD_EXTRAS OFF CACHE BOOL "" FORCE)
FetchContent_Declare(
    JUCE
    GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
    GIT_TAG 8.0.15
    GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(JUCE)
include(cmake/OptimiseJuceFlagCache.cmake)


juce_add_binary_data(LSampler24HelpData
    SOURCES
        "Help/LSampler24Help.html"
)

juce_add_plugin(LSampler24
    COMPANY_NAME "Lo-lo"
    BUNDLE_ID "org.lolo.lsampler24"
    PLUGIN_MANUFACTURER_CODE LoLo
    PLUGIN_CODE Ls24
    FORMATS VST3
    PRODUCT_NAME "LSampler-24"
    DESCRIPTION "Accessible 24-slot sampler"
    IS_SYNTH TRUE
    NEEDS_MIDI_INPUT TRUE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS TRUE
    COPY_PLUGIN_AFTER_BUILD FALSE
)

target_sources(LSampler24 PRIVATE
    Source/PluginProcessor.cpp
    Source/PluginProcessor.h
    Source/FXParameters.h
    Source/FXEngine.h
    Source/FXPanel.h
    Source/PluginEditor.cpp
    Source/PluginEditor.h
    Source/RackGui.h
    Source/ScreenReaderAnnouncer.cpp
    Source/ScreenReaderAnnouncer.h
    Source/MediaPasteExpansion.cpp
    Source/MediaPasteExpansion.h
    Source/ExtractedCacheFilename.h
    Source/MediaTrackGrouping.h
    Source/SamplePool.cpp
    Source/SamplePool.h
    Source/Parameters.h
    Source/PhaseRotation.h
    Source/ReaperItemWindow.h
    Source/ChromaticPasteMapping.h
    Source/SlotAudioState.h
    Source/SlotAudioState.cpp
    Source/SamplerVoice.cpp
    Source/SamplerVoice.h
    Source/FreeLfoTransport.h
    Source/LfoPolyrhythm.h
    Source/SliceState.h
    Source/SliceState.cpp
    Source/SliceEngine.h
    Source/SliceEngine.cpp
    Source/SliceEditor.h
    Source/SliceEditor.cpp
    Source/LibraryManager.cpp
    Source/LibraryManager.h
)

target_compile_features(LSampler24 PRIVATE cxx_std_20)
target_compile_definitions(LSampler24 PUBLIC
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
    JUCE_VST3_CAN_REPLACE_VST2=0
    JUCE_USE_MP3AUDIOFORMAT=1
)
target_link_libraries(LSampler24 PRIVATE
    LSampler24HelpData
    juce::juce_audio_utils
    juce::juce_dsp
    juce::juce_cryptography
    juce::juce_recommended_config_flags
    juce::juce_recommended_lto_flags
    juce::juce_recommended_warning_flags
)
if(WIN32)
    target_link_libraries(LSampler24 PRIVATE Uiautomationcore OleAut32 shell32 ole32 mfplat mfreadwrite mfuuid)
endif()


option(LSAMPLER_BUILD_TESTS "Build native sampler regression tests" OFF)
if(LSAMPLER_BUILD_TESTS)
    enable_testing()
    juce_add_console_app(LSampler24Tests PRODUCT_NAME "LSampler-24 Regression Tests")
    target_sources(LSampler24Tests PRIVATE Tests/SamplerTests.cpp Tests/SliceTests.cpp)
    target_compile_features(LSampler24Tests PRIVATE cxx_std_20)
    target_link_libraries(LSampler24Tests PRIVATE LSampler24 juce::juce_audio_utils)
    add_test(NAME sampler-regression COMMAND LSampler24Tests)
endif()

# TEST62 keeps the TEST59 audio-parity gate while adding the Sample Set engine.
option(LSAMPLER_BUILD_FILTER_TESTS "Build TEST59/candidate audio comparison and benchmark" OFF)
if(LSAMPLER_BUILD_FILTER_TESTS)
    enable_testing()
    juce_add_console_app(LSampler24FilterTests PRODUCT_NAME "LSampler Filter Comparison")
    target_sources(LSampler24FilterTests PRIVATE Tests/FilterParityTests.cpp Tests/ReferenceTEST59/SamplerVoice.cpp)
    target_compile_features(LSampler24FilterTests PRIVATE cxx_std_20)
    target_link_libraries(LSampler24FilterTests PRIVATE LSampler24 juce::juce_audio_utils
        juce::juce_recommended_config_flags
        juce::juce_recommended_lto_flags
        juce::juce_recommended_warning_flags)
    add_test(NAME filter-parity COMMAND LSampler24FilterTests "${CMAKE_BINARY_DIR}/filter-reports")
    set_tests_properties(filter-parity PROPERTIES TIMEOUT 600)

    # TEST165: run the actual LReaParams-style keyboard search algorithm on CI,
    # independent of the plugin editor/REAPER runtime.
    add_executable(LSampler24SearchTests Tests/IncrementalParameterSearchTests.cpp)
    target_compile_features(LSampler24SearchTests PRIVATE cxx_std_17)
    if(WIN32)
        # No NOMINMAX workaround on this target: test header isolation just as
        # the actual VST3 compile must. The search header defines it itself.
        target_link_libraries(LSampler24SearchTests PRIVATE user32)
    endif()
    add_test(NAME incremental-search COMMAND LSampler24SearchTests)
    add_executable(LSampler24KeyboardTests Tests/ParameterKeyboardThemeTests.cpp)
    target_compile_features(LSampler24KeyboardTests PRIVATE cxx_std_20)
    add_test(NAME keyboard-theme COMMAND LSampler24KeyboardTests)
    add_executable(LSampler24MidiCommandTests Tests/MidiCommandRouterTests.cpp)
    target_compile_features(LSampler24MidiCommandTests PRIVATE cxx_std_20)
    add_test(NAME midi-command-router COMMAND LSampler24MidiCommandTests)
    add_executable(LSampler24ShortcutTests Tests/ShortcutSettingsTests.cpp)
    target_compile_features(LSampler24ShortcutTests PRIVATE cxx_std_20)
    target_compile_definitions(LSampler24ShortcutTests PRIVATE JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0)
    target_link_libraries(LSampler24ShortcutTests PRIVATE juce::juce_gui_basics)
    add_test(NAME shortcut-settings COMMAND LSampler24ShortcutTests)


    # TEST169: compile and exercise the real native SWS path clipboard parser.
    juce_add_console_app(LSampler24ClipboardTests PRODUCT_NAME "LSampler Clipboard Path Tests")
    target_sources(LSampler24ClipboardTests PRIVATE Tests/ReaperClipboardPathTests.cpp)
    target_compile_features(LSampler24ClipboardTests PRIVATE cxx_std_20)
    target_link_libraries(LSampler24ClipboardTests PRIVATE juce::juce_core
        juce::juce_recommended_config_flags juce::juce_recommended_warning_flags)
    if(WIN32)
        target_link_libraries(LSampler24ClipboardTests PRIVATE user32 shell32)
    endif()
    add_test(NAME clipboard-paths COMMAND LSampler24ClipboardTests)

    # TEST180: pure-C++ regression test of cross-session chromatic paste.
    add_executable(LSampler24ChromaticPasteTests Tests/ChromaticPasteMappingTests.cpp)
    target_compile_features(LSampler24ChromaticPasteTests PRIVATE cxx_std_17)
    add_test(NAME chromatic-paste COMMAND LSampler24ChromaticPasteTests)
    add_executable(LSampler24MediaPasteTests Tests/MediaPasteGroupingTests.cpp)
    target_compile_features(LSampler24MediaPasteTests PRIVATE cxx_std_17)
    add_test(NAME media-paste-grouping COMMAND LSampler24MediaPasteTests)

    # TEST183: protective cache filename filter, JUCE-independent.
    add_executable(LSampler24CacheCleanupTests Tests/ExtractedCacheFilenameTests.cpp)
    target_compile_features(LSampler24CacheCleanupTests PRIVATE cxx_std_17)
    add_test(NAME extracted-cache-cleanup COMMAND LSampler24CacheCleanupTests)

    # TEST186: JUCE-independent Drift/Lace sound-engine regression.
    add_executable(LSampler24PolyrhythmTests Tests/LfoPolyrhythmTests.cpp)
    target_compile_features(LSampler24PolyrhythmTests PRIVATE cxx_std_17)
    add_test(NAME lfo-polyrhythm COMMAND LSampler24PolyrhythmTests)

    # TEST189: JUCE-independent phase-rotator magnitude and phase response.
    add_executable(LSampler24PhaseRotationTests Tests/PhaseRotationTests.cpp)
    target_compile_features(LSampler24PhaseRotationTests PRIVATE cxx_std_17)
    add_test(NAME phase-rotation COMMAND LSampler24PhaseRotationTests)

    # TEST170: JUCE-independent real transport detector/Free S&H seed test.
    add_executable(LSampler24FreeLfoTests Tests/FreeLfoTransportTests.cpp)
    target_compile_features(LSampler24FreeLfoTests PRIVATE cxx_std_17)
    add_test(NAME free-lfo-transport COMMAND LSampler24FreeLfoTests)

    # TEST176: validate the source-offset/length trim geometry without REAPER.
    add_executable(LSampler24ReaperItemWindowTests Tests/ReaperItemWindowTests.cpp)
    target_compile_features(LSampler24ReaperItemWindowTests PRIVATE cxx_std_17)
    add_test(NAME reaper-item-window COMMAND LSampler24ReaperItemWindowTests)
endif()

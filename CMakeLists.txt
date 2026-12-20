cmake_minimum_required(VERSION 3.22)
project(ABYSSAL VERSION 1.0.0)

# JUCE is fetched at configure time. An internet connection is required the first time.
include(FetchContent)
FetchContent_Declare(
    JUCE
    GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
    GIT_TAG 8.0.6
    GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(JUCE)

juce_add_plugin(ABYSSAL
    COMPANY_NAME "Forge Frequency"
    BUNDLE_ID "com.forgefrequency.abyssal"
    PLUGIN_MANUFACTURER_CODE FgFr
    PLUGIN_CODE Abys
    FORMATS VST3
    PRODUCT_NAME "ABYSSAL"
    DESCRIPTION "Heavy dark ambient effects processor"
    IS_SYNTH FALSE
    NEEDS_MIDI_INPUT FALSE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS FALSE
    COPY_PLUGIN_AFTER_BUILD TRUE
)

juce_generate_juce_header(ABYSSAL)

target_sources(ABYSSAL PRIVATE
    Source/PluginProcessor.cpp
    Source/PluginProcessor.h
    Source/PluginEditor.cpp
    Source/PluginEditor.h
)

target_compile_features(ABYSSAL PRIVATE cxx_std_17)
target_compile_definitions(ABYSSAL PUBLIC
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
    JUCE_VST3_CAN_REPLACE_VST2=0
)

target_link_libraries(ABYSSAL PRIVATE
    juce::juce_audio_utils
    juce::juce_dsp
    PUBLIC
    juce::juce_recommended_config_flags
    juce::juce_recommended_lto_flags
    juce::juce_recommended_warning_flags
)

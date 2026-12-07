cmake_minimum_required(VERSION 3.22)
project(JQ_ONE VERSION 1.0.0 LANGUAGES CXX)

include(FetchContent)
FetchContent_Declare(JUCE
    GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
    GIT_TAG 8.0.6
    GIT_SHALLOW TRUE)
FetchContent_MakeAvailable(JUCE)

juce_add_plugin(JQOne
    COMPANY_NAME "AUDIO TREE"
    BUNDLE_ID "com.audiotree.jqone"
    PLUGIN_MANUFACTURER_CODE AuTr
    PLUGIN_CODE Jq01
    PRODUCT_NAME "JQ ONE"
    DESCRIPTION "AUDIO TREE parametric equalizer"
    FORMATS VST3
    IS_SYNTH FALSE
    NEEDS_MIDI_INPUT FALSE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    COPY_PLUGIN_AFTER_BUILD FALSE
    VST3_CATEGORIES Fx EQ)

juce_generate_juce_header(JQOne)

target_sources(JQOne PRIVATE
    Source/PluginProcessor.cpp
    Source/PluginProcessor.h
    Source/PluginEditor.cpp
    Source/PluginEditor.h)

target_compile_features(JQOne PRIVATE cxx_std_17)
target_compile_definitions(JQOne PUBLIC
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
    JUCE_VST3_CAN_REPLACE_VST2=0)

target_link_libraries(JQOne PRIVATE
    juce::juce_audio_utils
    juce::juce_dsp
    PUBLIC
    juce::juce_recommended_config_flags
    juce::juce_recommended_lto_flags
    juce::juce_recommended_warning_flags)

cmake_minimum_required(VERSION 3.22)
project(WTVocalStudio VERSION 1.0.0)
if(NOT DEFINED JUCE_DIR)
  set(JUCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/JUCE" CACHE PATH "Path to JUCE")
endif()
add_subdirectory("${JUCE_DIR}" JUCE)
juce_add_plugin(WTVocalStudio
  COMPANY_NAME "Will Teclas"
  BUNDLE_ID "com.willteclas.wtvocalstudio"
  PLUGIN_MANUFACTURER_CODE Wtcs
  PLUGIN_CODE Wtvs
  FORMATS VST3
  PRODUCT_NAME "WT VOCAL STUDIO"
  IS_SYNTH FALSE NEEDS_MIDI_INPUT FALSE NEEDS_MIDI_OUTPUT FALSE IS_MIDI_EFFECT FALSE)
juce_generate_juce_header(WTVocalStudio)
target_sources(WTVocalStudio PRIVATE Source/PluginProcessor.cpp Source/PluginEditor.cpp)
target_compile_features(WTVocalStudio PRIVATE cxx_std_17)
target_compile_definitions(WTVocalStudio PUBLIC JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0)
target_link_libraries(WTVocalStudio PRIVATE juce::juce_audio_utils juce::juce_dsp)

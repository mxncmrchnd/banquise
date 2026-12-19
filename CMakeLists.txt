cmake_minimum_required(VERSION 3.22)

project(Banquise VERSION 0.0.2)

# JUCE: use a local checkout if JUCE_DIR is given (cmake -B build -DJUCE_DIR=path/to/JUCE),
# otherwise download it.
set(JUCE_DIR "" CACHE PATH "Local JUCE checkout (leave empty to download JUCE automatically)")

if(JUCE_DIR)
    add_subdirectory(${JUCE_DIR} JUCE)
else()
    include(FetchContent)
    FetchContent_Declare(
        juce
        GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
        GIT_TAG 8.0.12
        GIT_SHALLOW TRUE
    )
    FetchContent_MakeAvailable(juce)
endif()

set(BANQUISE_FORMATS VST3 Standalone)
if(APPLE)
    list(APPEND BANQUISE_FORMATS AU)
endif()

juce_add_plugin(Banquise
    VERSION ${PROJECT_VERSION}
    COMPANY_NAME "Maxence Marchand"
    BUNDLE_ID "com.maxencemarchand.banquise"
    IS_SYNTH FALSE
    NEEDS_MIDI_INPUT FALSE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    COPY_PLUGIN_AFTER_BUILD FALSE
    PLUGIN_MANUFACTURER_CODE Bnqs
    PLUGIN_CODE Bnqs
    FORMATS ${BANQUISE_FORMATS}
    PRODUCT_NAME "Banquise")

juce_add_binary_data(BanquiseAssets
    HEADER_NAME BinaryData.h
    NAMESPACE BinaryData
    SOURCES
        assets/KodeMono.ttf
        assets/logo.png
        assets/ManropeBold.ttf
        assets/ManropeRegular.ttf
)

target_compile_options(BanquiseAssets PRIVATE $<TARGET_PROPERTY:Banquise,COMPILE_OPTIONS>)
target_include_directories(BanquiseAssets PRIVATE $<TARGET_PROPERTY:Banquise,INCLUDE_DIRECTORIES>)

target_sources(Banquise
    PRIVATE
        src/PluginEditor.cpp
        src/PluginProcessor.cpp
        src/ParameterLayout.cpp
        src/DSP/DynamicsStage.cpp
        src/DSP/BandCompressor.cpp
        src/DSP/MasterCompressor.cpp
        src/DSP/ThreeBandSplitter.cpp
        src/GUI/BandMeter.cpp
        src/GUI/LabeledKnob.cpp
        src/GUI/StageSection.cpp
        src/GUI/LightToggle.cpp
        src/GUI/BandStrip.cpp
        src/GUI/MasterStrip.cpp
        src/GUI/CrossoverControls.cpp
        src/GUI/BanquiseLookAndFeel.cpp)

# lets files include "Parameters.h", "DSP/...", "GUI/..." from any folder
target_include_directories(Banquise PRIVATE src)

target_compile_definitions(Banquise
    PRIVATE
        JUCE_WIN_PER_MONITOR_DPI_AWARE=0
        JUCE_DIRECT2D=0
    PUBLIC
        JUCE_WEB_BROWSER=0
        JUCE_USE_CURL=0
        JUCE_VST3_CAN_REPLACE_VST2=0)

target_link_libraries(Banquise
    PRIVATE
        BanquiseAssets
        juce::juce_audio_utils
        juce::juce_dsp
    PUBLIC
        juce::juce_recommended_config_flags
        juce::juce_recommended_warning_flags)

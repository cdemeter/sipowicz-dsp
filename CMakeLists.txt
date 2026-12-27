cmake_minimum_required(VERSION 3.22)
project(SipowiczSensitivityTraining VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Source files
set(SOURCE_FILES
    src/SipowiczDSP.cpp
    src/PluginProcessor.cpp
)

# Shared DSP library
add_library(SipowiczCore STATIC ${SOURCE_FILES})
target_include_directories(SipowiczCore PUBLIC include)

# When compiling with JUCE / iPlug2 submodule:
# juce_add_plugin(SipowiczSensitivityTraining
#     COMPANY_NAME "DSMedia"
#     PLUGIN_MANUFACTURER_CODE DsMe
#     PLUGIN_CODE Sipp
#     FORMATS VST3 AU AUv3 Standalone
#     PRODUCT_NAME "Sipowicz Sensitivity Training"
# )

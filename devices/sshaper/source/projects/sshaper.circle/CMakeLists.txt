cmake_minimum_required(VERSION 3.19)

# Legacy Max SDK scripts: the folder name becomes the external's name ("sshaper_tilde" -> "sshaper~").
set(BUNDLE_IDENTIFIER "sshaper-circle")
include(${MAX_SDK_BASE}/script/max-pretarget.cmake)

include_directories("${C74_INCLUDES}")

add_library(${PROJECT_NAME} MODULE sshaper.circle.cpp)
target_compile_features(${PROJECT_NAME} PRIVATE cxx_std_17)
target_compile_options(${PROJECT_NAME} PRIVATE -O3)

include(${MAX_SDK_BASE}/script/max-posttarget.cmake)

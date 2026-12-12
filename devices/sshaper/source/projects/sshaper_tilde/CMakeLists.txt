cmake_minimum_required(VERSION 3.19)

# Legacy Max SDK scripts: the folder name becomes the external's name ("sshaper_tilde" -> "sshaper~").
include(${MAX_SDK_BASE}/script/max-pretarget.cmake)

include_directories("${C74_INCLUDES}")

add_library(${PROJECT_NAME} MODULE sshaper_tilde.cpp)
target_compile_features(${PROJECT_NAME} PRIVATE cxx_std_17)
target_compile_options(${PROJECT_NAME} PRIVATE -O3)
# 12a (user 12-12, "go"; their Mac is a 2015 Intel): the Intel half uses AVX (every Intel Mac from 2011 on; about 9 %
# lighter, measured on the CPU bench). A Mac older than 2011 cannot load this external. Apple Silicon is unchanged.
if(APPLE)
  target_compile_options(${PROJECT_NAME} PRIVATE -Xarch_x86_64 -mavx)
endif()

include(${MAX_SDK_BASE}/script/max-posttarget.cmake)

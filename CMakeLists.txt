cmake_minimum_required(VERSION 3.18)
project(llm_agent_engine LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_BUILD_TYPE Release)

add_definitions(-DGGLM_USE_AVX2)

set(LLAMA_ROOT ${PROJECT_SOURCE_DIR}/thirdparty/llama.cpp)

# 明确添加 llama 头文件路径
include_directories(
    ${PROJECT_SOURCE_DIR}
    ${PROJECT_SOURCE_DIR}/src
    ${LLAMA_ROOT}
    ${LLAMA_ROOT}/include
    ${LLAMA_ROOT}/common
    ${LLAMA_ROOT}/ggml
)

# 添加 llama.cpp 子项目
add_subdirectory(${LLAMA_ROOT} ${CMAKE_BINARY_DIR}/llama_build)

find_library(SECCOMP_LIB seccomp)
if(NOT SECCOMP_LIB)
    message(WARNING "seccomp library not found")
    set(SECCOMP_LIB "")
endif()

find_package(PkgConfig QUIET)
if(PkgConfig_FOUND)
    pkg_check_modules(CAPNP capnp)
    if(CAPNP_FOUND)
        include_directories(${CAPNP_INCLUDE_DIRS})
        link_directories(${CAPNP_LIBRARY_DIRS})
    endif()
endif()

set(CPP_SOURCES
    src/main.cpp
    src/inference/InferenceEngine.cpp
    src/inference/KVCachePool.cpp
    src/agent/AgentFSM.cpp
    src/sandbox/Sandbox.cpp
    src/rpc/ToolRpc.cpp
)

add_executable(llm_agent ${CPP_SOURCES})

target_link_libraries(llm_agent
    llama
    ${SECCOMP_LIB}
    ${CAPNP_LIBRARIES}
    pthread
    dl
    m
)

if(SECCOMP_LIB)
    target_compile_definitions(llm_agent PRIVATE -DHAVE_SECCOMP)
endif()

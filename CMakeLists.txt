cmake_minimum_required(VERSION 3.15)
project(pytexrecon LANGUAGES CXX VERSION 0.1.0)

# ##############################################################################
# 检查依赖和子模块
# ##############################################################################
if(NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/vendor/mvs-texturing/CMakeLists.txt")
    message(FATAL_ERROR 
        "mvs-texturing submodule not found! Please run:\n"
        "  git submodule update --init --recursive\n"
        "to fetch the mvs-texturing source code."
    )
endif()

# 找到 pybind11
find_package(pybind11 REQUIRED)
message(STATUS "Found pybind11: ${pybind11_VERSION}")

# ##############################################################################
# 编译 mvs-texturing 核心库（作为子模块）
# ##############################################################################
set(MVS_TEXTURE_BUILD_APPS OFF CACHE BOOL "Disable mvs-texturing apps" FORCE)
set(MVS_TEXTURE_BUILD_EXAMPLES OFF CACHE BOOL "Disable mvs-texturing examples" FORCE)
add_subdirectory(vendor/mvs-texturing EXCLUDE_FROM_ALL)

# ##############################################################################
# 编译 Python 绑定模块
# ##############################################################################
pybind11_add_module(pytexrecon_core 
    src/bindings.cpp
)

# 链接 mvs-texturing 核心库
target_link_libraries(pytexrecon_core PRIVATE
    mvs-texturing
    pybind11::module
)

# 配置编译选项
target_compile_features(pytexrecon_core PRIVATE cxx_std_17)
target_compile_definitions(pytexrecon_core PRIVATE 
    VERSION_INFO="${PROJECT_VERSION}"
    MVS_TEXTURE_ROOT="${CMAKE_CURRENT_SOURCE_DIR}/vendor/mvs-texturing"
)

# ##############################################################################
# 安装配置
# ##############################################################################
install(TARGETS pytexrecon_core
    DESTINATION pytexrecon
    COMPONENT python
)

# 安装 Python 包装器
install(DIRECTORY src/pytexrecon/
    DESTINATION pytexrecon
    COMPONENT python
    FILES_MATCHING PATTERN "*.py"
)

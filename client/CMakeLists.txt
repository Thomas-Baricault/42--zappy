cmake_minimum_required(VERSION 3.20)


include("${CMAKE_SOURCE_DIR}/config.cmake")


list(PREPEND CMAKE_PREFIX_PATH "${CMAKE_CURRENT_SOURCE_DIR}/../.env")


project(${NAME}
    LANGUAGES CXX
)


include(GNUInstallDirs)


set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/../bin")


separate_arguments(PACKAGES)
separate_arguments(TARGETS)
separate_arguments(SRC)


list(TRANSFORM SRC REPLACE "^(.+)$" "\\1.cpp")

add_executable(${NAME}
    ${SRC}
)


target_include_directories(${NAME}
    PRIVATE
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
)

target_include_directories(${NAME}
    SYSTEM PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}/../gfx/lib/miniaudio"
)


target_compile_features(${NAME}
    PRIVATE
        cxx_std_23
)


target_compile_options(${NAME}
    PRIVATE
        -Wall
        -Werror
        -Wextra
)


foreach(PACKAGE ${PACKAGES})
    find_package(${PACKAGE} REQUIRED)
endforeach()

target_link_libraries(${NAME}
    PRIVATE
        ${TARGETS}
)

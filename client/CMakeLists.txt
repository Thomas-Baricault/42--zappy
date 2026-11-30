cmake_minimum_required(VERSION 3.20)


include("${CMAKE_SOURCE_DIR}/config.cmake")


if(ENV)

    set(CMAKE_INSTALL_PREFIX
        "${ENV}"
        CACHE PATH "Install prefix"
        FORCE
    )

    list(PREPEND CMAKE_PREFIX_PATH "${ENV}")
    list(PREPEND CMAKE_INCLUDE_PATH "${ENV}/include")
    list(PREPEND CMAKE_LIBRARY_PATH "${ENV}/lib")
    list(PREPEND CMAKE_PROGRAM_PATH "${ENV}/bin")

endif()


project(${NAME}
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)


set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/../bin")


separate_arguments(PACKAGES)
separate_arguments(TARGETS)
separate_arguments(SRC)


add_executable(${NAME}
    ${SRC}
)


target_include_directories(${NAME}
    PRIVATE
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/../common>
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/../common/world>
        $<INSTALL_INTERFACE:include>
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

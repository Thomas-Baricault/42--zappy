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

# Permet au binaire ../bin/gfx de trouver les .so d'Ultralight automatiquement
set(CMAKE_BUILD_RPATH "${ULTRALIGHT_BIN}")
set(CMAKE_INSTALL_RPATH "$ORIGIN/../gfx/lib/Ultralight/bin")
set(CMAKE_BUILD_WITH_INSTALL_RPATH ON)

separate_arguments(PACKAGES)
separate_arguments(TARGETS)
separate_arguments(SRC)


add_executable(${NAME}
    ${SRC}
)

# SYSTEM ignore les warnings internes d'Ultralight malgré -Werror
target_include_directories(${NAME}
    SYSTEM PRIVATE
        "${ULTRALIGHT_INC}"
)

add_custom_command(TARGET ${NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${ULTRALIGHT_DIR}/resources"
        "${CMAKE_CURRENT_SOURCE_DIR}/web/dist/resources"
    COMMENT "Copie de resources/ dans web/dist/resources"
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

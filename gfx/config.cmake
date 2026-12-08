set(NAME "gfx")

set(ULTRALIGHT_DIR "${CMAKE_CURRENT_SOURCE_DIR}/lib/Ultralight")
set(ULTRALIGHT_INC "${ULTRALIGHT_DIR}/include")
set(ULTRALIGHT_BIN "${ULTRALIGHT_DIR}/bin")

set(PACKAGES
)

set(TARGETS
    "${ULTRALIGHT_BIN}/libUltralightCore.so"
    "${ULTRALIGHT_BIN}/libUltralight.so"
    "${ULTRALIGHT_BIN}/libWebCore.so"
    "${ULTRALIGHT_BIN}/libAppCore.so"
    pthread
)

set(SRC
    main.cpp
	Window/ZappyWindow.cpp
)

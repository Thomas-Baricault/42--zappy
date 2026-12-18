set(NAME "gfx")

set(ULTRALIGHT_DIR "${CMAKE_CURRENT_SOURCE_DIR}/lib/Ultralight")
set(ULTRALIGHT_INC "${ULTRALIGHT_DIR}/include")
set(ULTRALIGHT_BIN "${ULTRALIGHT_DIR}/bin")

set(PACKAGES
    tbaricault_cli
    tbaricault_sockets
)

set(TARGETS
    tbaricault::cli
    tbaricault::sockets
    "${ULTRALIGHT_BIN}/libUltralightCore.so"
    "${ULTRALIGHT_BIN}/libUltralight.so"
    "${ULTRALIGHT_BIN}/libWebCore.so"
    "${ULTRALIGHT_BIN}/libAppCore.so"
    pthread
    dl
    m
)

set(SRC
    main
    Audio/AudioManager
    Network/TcpConnection
	Window/ZappyWindow
)

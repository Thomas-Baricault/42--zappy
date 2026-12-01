set(NAME "server")

set(PACKAGES
    tbaricault_cli
    tbaricault_math
    tbaricault_sockets
)

set(TARGETS
    tbaricault::cli
    tbaricault::math
    tbaricault::sockets
)

set(SRC
    main
    Server
    Map
)

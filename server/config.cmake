set(NAME "server")

set(PACKAGES
    tbaricault_cli
    tbaricault_sockets
)

set(TARGETS
    tbaricault::cli
    tbaricault::sockets
)

set(SRC
    main
    Server
)

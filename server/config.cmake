set(NAME "server")

set(PACKAGES
    tbaricault_cli
    tbaricault_math
    tbaricault_sockets
    tbaricault_str
)

set(TARGETS
    tbaricault::cli
    tbaricault::math
    tbaricault::sockets
    tbaricault::str
)

set(SRC
    game/Map
    network/Client
    network/Server
    protocol/commands/AdvanceCommand
    protocol/commands/AiCommand
    utils/NullBuffer
    main
)

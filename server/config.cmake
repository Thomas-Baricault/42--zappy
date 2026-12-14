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
    game/Cell
    game/Direction
    game/Egg
    game/Incantation
    game/Inventory
    game/Item
    game/Map
    game/Random
    game/Team
    game/Trantorian
    network/Client
    network/Server
    protocol/Command
    protocol/Response
    main
)

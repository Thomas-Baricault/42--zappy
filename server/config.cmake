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
    game/Game
    game/Inventory
    game/Item
    game/Map
    game/Trantorian
    game/View
    network/Client
    network/Server
    protocol/commands/BaseCommand
    protocol/commands/CommandAdvance
    protocol/commands/CommandBroadcast
    protocol/commands/CommandConnectNbr
    protocol/commands/CommandDrop
    protocol/commands/CommandFork
    protocol/commands/CommandIncantation
    protocol/commands/CommandInventory
    protocol/commands/CommandKick
    protocol/commands/CommandLeft
    protocol/commands/CommandRight
    protocol/commands/CommandSee
    protocol/commands/CommandTake
    protocol/responses/ResponseKo
    protocol/responses/ResponseOk
    protocol/responses/ResponseString
    main
)

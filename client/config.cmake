set(NAME "client")

set(PACKAGES
    tbaricault_sockets
)

set(TARGETS
    tbaricault::sockets
    pthread
    dl
    m
)

set(SRC
    main
    Audio/AudioManager
    IA/PlayerAI
    Parameters/ArgumentsParser
    Network/TcpConnection
    Protocol/LineReader
    Protocol/ServerHandshake
    Protocol/ClientProtocol
    Protocol/PlayerState
)

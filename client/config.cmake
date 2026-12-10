set(NAME "client")

set(PACKAGES
    tbaricault_sockets
)

set(TARGETS
    tbaricault::sockets
)

set(SRC
    main
    Parameters/ArgumentsParser
    Network/TcpConnection
    Protocol/LineReader
    Protocol/ServerHandshake
    Protocol/ClientProtocol
    Protocol/PlayerState
)

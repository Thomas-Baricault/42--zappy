set(NAME "client")

set(PACKAGES
    tbaricault_sockets
)

set(TARGETS
    tbaricault::sockets
)

set(SRC
    main.cpp
    Parameters/ArgumentsParser.cpp
    Network/TcpConnection.cpp
    Protocol/LineReader.cpp
    Protocol/ServerHandshake.cpp
    Protocol/ClientProtocol.cpp
)

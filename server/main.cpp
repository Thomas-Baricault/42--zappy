#include <iostream>
#include <stdexcept>
#include <system_error>

#include "../common/Colors.hpp"
#include "config/Options.hpp"
#include "network/Server.hpp"


int main(int aArgc, char **aArgv)
{
    try
    {
        Server vServer(ParseOptions(aArgc, aArgv));
        vServer.Run();
    }
    catch (const std::invalid_argument &aError)
    {
        std::cerr << Red << "Server : " << aError.what() << Reset_Color << '\n'
                  << Yellow << "Usage : ./server -p <port> -x <width> -y <height> "
                  << "-n <team> [<team> ...] -c <nb> -t <t>" << Reset_Color << '\n';
        return 84;
    }
    catch (const std::system_error &aError)
    {
        std::cerr << Red << "Server : " << aError.what() << Reset_Color << '\n';
        return 84;
    }
    return 0;
}

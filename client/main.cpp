#include <exception>
#include <iostream>

#include <../common/Colors.hpp>
#include <Parameters/ArgumentsParser.hpp>


int main(int aArgc, char **aArgv)
{
    try
    {
        ArgumentsParser::ParseArguments(aArgc, aArgv);
    }
    catch (const std::exception &aError)
    {
        std::cerr << Deny << Red << " " << aError.what() << Reset_Color << std::endl;
        return 1;
    }

    return 0;
}

#pragma once

#include "Parameters.hpp"


class ArgumentsParser
{
    public :
        static Parameters ParseArguments(int aArgc, char **aArgv);
};
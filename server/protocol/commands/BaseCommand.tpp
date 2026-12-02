#pragma once

#include "BaseCommand.hpp"


template<typename... T>
const BaseCommand::Data &BaseCommand::GetData()
{
    static Data vData = []
    {
        Data vData;
        (
            vData.emplace(
                T::GetName(),
                std::make_pair(
                    T::NewInstance,
                    T::GetCli
                )
            ),
            ...
        );
        return vData;
    }();
    return vData;
}

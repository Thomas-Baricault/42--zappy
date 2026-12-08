#include "Cell.hpp"
#include "Map.hpp"
#include "Trantorian.hpp"
#include "View.hpp"


View::View(const Trantorian &aTrantorian)
{
    for (int i = 0; i <= aTrantorian.GetLevel(); i++)
    {
        for (int j = -i; j <= i; j++)
        {
            Cell &vCell = Map::Instance()[
                Map::Instance().Clamp(
                    aTrantorian.GetDirection().Vector() * i +
                    aTrantorian.GetDirection().Left().Vector() * j
                )
            ];
            std::vector<std::string> vData;
            for (const auto &[vItem, vCount] : vCell.GetItems().All())
                for (int k = 0; k < vCount; k++)
                    vData.push_back(vItem);
            for (auto vId : vCell.GetTrantorians())
                if (vId != aTrantorian.GetId())
                    vData.push_back("player");
            this->mData.emplace_back(std::move(vData));
        }
    }
    return;
}


View::operator std::string() const
{
    std::string vResult = "{";
    bool vFirst = true;
    for (const auto &vCell : this->mData)
    {
        if (!vFirst)
            vResult += ", ";
        bool vFirst2 = true;
        for (const auto &vElement : vCell)
        {
            if (!vFirst2)
                vResult += " ";
            vResult += vElement;
            vFirst2 = false;
        }
        vFirst = false;
    }
    return vResult + '}';
}

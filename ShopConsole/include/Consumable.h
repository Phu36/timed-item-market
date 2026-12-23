#pragma once
#include <Item.h>

class Consumable : public Item{
public:
    Consumable(const ItemInfo& itemInfo, string name, int quantity);
    bool Use() override;
};


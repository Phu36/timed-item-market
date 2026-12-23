#pragma once
#include <Item.h>

class Equipment : public Item{
private:
    int durability;

public:
    Equipment(const ItemInfo& itemInfo, string name, int quantity);
    void Use() override;
    int getDurability();
    void setDurability(int durability);
};


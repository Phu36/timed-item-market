#pragma once
#include<Item.h>
#include<vector>
#include <memory>
class Bag
{
private:
    vector<Item*> items;
    int maxSlots;
public:
    Bag(int maxSlots);
    ~Bag();

    bool addItem(Item* item);
    bool removeItem(int index, int quantity);
    bool hasSpace(const Item& item, int quantity);
    int getUsedSlots() const;
    int getMaxSlots() const;
    void display();
    Item* getItem(int index) const;
};


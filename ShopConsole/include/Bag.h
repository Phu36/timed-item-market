#pragma once
#include<Item.h>
#include<vector>
#include <memory>
class Bag
{
private:
     vector<unique_ptr<Item>> items;
    int maxSlots;
public:
    Bag(int maxSlots);

    void addItem(const Item& item, int quantity);
    void removeItem(int index, int quantity);
    bool hasSpace(const Item& item, int quantity);
    void display();
};


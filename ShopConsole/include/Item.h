#pragma once
#include <string>
#include <memory>
using namespace std;

struct ItemInfo{
    int id;
    double price;
    int strengthBonus;
    int healthBonus;
    int duration;
    char rank;
    bool isStackable;
};

class Item{
private:
    ItemInfo itemInfo;
    string name;
    int quantity;
    
public:
    Item(const ItemInfo& itemInfo, string name, int quantity);
    virtual ~Item();
    virtual bool Use();

    const ItemInfo& getItemInfo() const;
    string getName() const;
    int getQuantity() const;

    void setName(string name);
    void setQuantity(int quantity);

};



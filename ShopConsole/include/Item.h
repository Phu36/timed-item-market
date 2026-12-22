#pragma once
#include <string>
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
    //ham use ao
    virtual void Use() = 0;
    //getter
    const ItemInfo& getItemInfo() const;
    string getName();
    int getQuantity();
    //setter
    void setName(string name);
    void setQuantity(int quantity);

};



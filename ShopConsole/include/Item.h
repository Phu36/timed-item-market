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
    //ham use ao
    virtual void Use();
    //getter
    const ItemInfo& getItemInfo() const;
    string getName() const;
    int getQuantity() const;
    //setter
    void setName(string name);
    void setQuantity(int quantity);

};



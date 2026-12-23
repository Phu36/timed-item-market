#include<Item.h>

Item::Item(const ItemInfo& itemInfo, string name, int quantity)
    :itemInfo(itemInfo), name(name), quantity(quantity){

}

Item::~Item(){}

const ItemInfo& Item::getItemInfo() const {
    return itemInfo;
}

bool Item::Use() {
    return false;
}

string Item::getName() const{
    return name;
}

int Item::getQuantity() const{
    return quantity;
}

void Item::setName(string name){
    if (!name.empty())
    {
        this->name=name;
    }

}

void Item::setQuantity(int quantity){
    if (quantity>=0)
    {
        this->quantity=quantity;
    }
    
}
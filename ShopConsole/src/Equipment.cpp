#include <Equipment.h>
#include<iostream>
using namespace std;

Equipment::Equipment(const ItemInfo& itemInfo, string name, int quantity) : Item(itemInfo, name, quantity), durability(100){};
bool Equipment::Use(){
    if (durability<=0)
    {
        cout << "Trang bi da bi hong, can mua trang bi moi" << endl;
        return false;
    }
    durability-=10;
    cout << "Da su dung trang bi: " << getName() << '\n';
    cout << "Tang: " << getItemInfo().healthBonus << " sinh luc va " << getItemInfo().strengthBonus << " suc manh" <<'\n';
    cout << "Hieu luc trong: " << getItemInfo().duration << " giay" << endl;
    return true;
}
int Equipment::getDurability(){
    return durability;
}

void Equipment::setDurability(int durability) {
    if (durability >= 0 && durability <= 100) {
        this->durability = durability;
    }
}
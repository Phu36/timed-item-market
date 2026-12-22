#include <Equipment.h>
#include<iostream>
using namespace std;

Equipment::Equipment(const ItemInfo& itemInfo, string name, int quantity) : Item(itemInfo, name, quantity), durability(100){};
void Equipment::Use(){
    if (durability<=0)
    {
        cout << "Trang bi da bi hong, can mua trang bi moi" << endl;
        return;
    }
    durability-=10;
    cout << "Da su dung trang bi: " << getName() << '\n';
    cout << "Tang: " << getItemInfo().healthBonus << " sinh luc va " << getItemInfo().strengthBonus << " suc manh" <<'\n';
    cout << "Hieu luc trong: " << getItemInfo().duration << " giay" << endl;
}
unique_ptr<Item> Equipment::clone() const {
    return make_unique<Equipment>(*this);
}
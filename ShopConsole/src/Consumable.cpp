#include<Consumable.h>
#include<iostream>
using namespace std;

Consumable::Consumable(const ItemInfo& itemInfo, string name, int quantity) : Item(itemInfo, name, quantity){};
bool Consumable::Use(){
    if (getQuantity()<=0)
    {
        cout << "Da het vat phan, can mua them";
        return false;
    }
    cout << "Ban da su dung vat phan: " << getName() << endl;
    cout << "Suc manh tang them: " << getItemInfo().strengthBonus << endl;
    cout << "Sinh luc tang ten: " << getItemInfo().healthBonus << endl;
    cout << "Hieu luc trong: " << getItemInfo().duration << " giay" << endl;
    return true;
    
}

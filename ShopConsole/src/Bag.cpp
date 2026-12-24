#include "Bag.h"
#include "Consumable.h"
#include "Equipment.h"
#include <iostream>

using namespace std;

Bag::Bag(int maxSlots) : maxSlots(maxSlots) {
}

//giai phong bo nho
Bag::~Bag() {
    for (Item* item : items) {
        delete item;
    }
    items.clear();
}

//kiem tra tui con trong hay khong
bool Bag::hasSpace(const Item& item, int quantity){
    if (quantity <= 0) {
        return false;
    }

    // Vat pham co the xep chong
    if (item.getItemInfo().isStackable) {

        for (const auto& currentItem : items) {
            if (currentItem->getItemInfo().id == item.getItemInfo().id) {
                return true;
            }
        }

        return items.size() + 1 <= maxSlots;
    }

    //trang bi khong the xep chong
    return items.size() + quantity <= maxSlots;
}

bool Bag::addItem(Item* item) {
    if (item == nullptr) {
        return false;
    }
    int quantity = item->getQuantity();
    if (!hasSpace(*item, quantity)) {
        cout << "Tui khong du cho trong\n";
        delete item;
        return false;
    }
    //vat pham co the xep chong
    if (item->getItemInfo().isStackable) {
        for (Item* currentItem : items) {
            if (currentItem->getItemInfo().id == item->getItemInfo().id) {
                currentItem->setQuantity(currentItem->getQuantity() + quantity);
                delete item;
                cout << "Them thanh cong\n";
                return true;
            }
        }
        //them vat pham moi vao tui
        items.push_back(item);
    }else{
        for (size_t i = 0; i < quantity; i++)
        {
            Item* newItem = new Equipment(item->getItemInfo(), item->getName(), 1);
            items.push_back(newItem);
        }
        
    }
    

    cout << "Them thanh cong\n";
    return true;
}

//xoa vat pham
bool Bag::removeItem(int index, int quantity) {
    if (index < 0 || index >= static_cast<int>(items.size())
        || quantity <= 0) {
        cout << "So luong khong hop le\n";
        return false;
    }
    Item* item = items[index];

    //vat pham khong the xep chong
    if (!item->getItemInfo().isStackable) {

        if (quantity != 1) {
            cout << "Chi co the ban 1 vat pham\n";
            return false;
        }

        delete item;
        items.erase(items.begin() + index);

        return true;
    }

    //vat pham co the xep chong
    if (quantity > item->getQuantity()) {
        cout << "Khong du vat pham de ban\n";
        return false;
    }
    item->setQuantity(item->getQuantity() - quantity);

    //het so luong thi xoa vat pham
    if (item->getQuantity() == 0) {
        delete item;
        items.erase(items.begin() + index);
    }

    return true;
}

int Bag::getUsedSlots() const {
    return items.size();
}

int Bag::getMaxSlots() const {
    return maxSlots;
}

// Hien thi tui do
void Bag::display() {

    if (items.empty()) {
        cout << "Tui rong\n";
        return;
    }

    cout << "\n---TUI DO CUA NGUOI CHOI---\n";

    for (int i = 0; i < static_cast<int>(items.size()); i++) {

        cout << "Slot: " << i << endl;
        cout << "Item ID: " << items[i]->getItemInfo().id << endl;
        cout << "Name: " << items[i]->getName() << endl;
        cout << "Quantity: " << items[i]->getQuantity() << endl;

        // Hien thi do ben neu la Equipment
        Equipment* equipment = dynamic_cast<Equipment*>(items[i]);

        if (equipment != nullptr) {
            cout << "Durability: " << equipment->getDurability() << endl;
        }

        cout << "-------------------------\n";
    }

    cout << "Slot toi da: " << items.size() << "/" << maxSlots << endl;
}

Item* Bag::getItem(int index) const {
    if (index < 0 || index >= items.size()) {
        return nullptr;
    }

    return items[index];
}
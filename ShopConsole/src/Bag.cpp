#include <Bag.h>
#include <iostream>


Bag::Bag(int maxSlots) : maxSlots(maxSlots) {};

// Kiểm tra túi còn chỗ hay không
bool Bag::hasSpace(const Item& item, int quantity){
    if (quantity <= 0) {
        return false;
    }

    //vat pham co the xep chong
    if (item.getItemInfo().isStackable) {

        //kiem tra da co trong tui do chua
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

void Bag::addItem(const Item& item, int quantity) {

    if (!hasSpace(item, quantity)) {
        cout << "Tui khong du cho trong\n";
        return;
    }
    //vat pham co the xep chong
    if (item.getItemInfo().isStackable) {

        //kiem tra da co trong tui chua
        for (auto& currentItem : items) {

            if (currentItem->getItemInfo().id == item.getItemInfo().id) {

                currentItem->setQuantity(
                    currentItem->getQuantity() + quantity
                );
                cout << "Them thanh cong\n";
                return;
            }
        }

        //chua ton tai thi tao ban sao
        unique_ptr<Item> newItem = item.clone();

        newItem->setQuantity(quantity);

        items.push_back(move(newItem));
    }

    //trang bi khong the xep chong
    else {

        for (int i = 0; i < quantity; i++) {

            // Mỗi vật phẩm là một object riêng biệt
            unique_ptr<Item> newItem = item.clone();

            newItem->setQuantity(1);

            items.push_back(move(newItem));
        }
    }

    cout << "Added item successfully!\n";
}

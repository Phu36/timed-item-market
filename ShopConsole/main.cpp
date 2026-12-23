#include <iostream>
#include <string>
#include <vector>
#include <TradeRules.h>
#include <Player.h>
#include <Item.h>
#include <Consumable.h>
#include <Equipment.h>
#include<DataLoader.h>
#include <iomanip>

using namespace std;


bool loadItemCatalog(vector<Item*>& itemCatalog) {
    int rowCount = DL_getCountRow();

    for (int row = 0; row < rowCount; row++) {
        int id = DL_getFieldint(row, 0, -1);

        const char* name = DL_getFieldString(row, 1);
        const char* type = DL_getFieldString(row, 2);
        const char* rankValue = DL_getFieldString(row, 3);

        double price = DL_getFieldDouble(row, 4, -1);
        int strengthBonus = DL_getFieldint(row, 5, 0);
        int healthBonus = DL_getFieldint(row, 6, 0);
        int duration = DL_getFieldint(row, 7, 0);

        //kiem tra du lieu vao
        if (id <= 0 || name == nullptr || type == nullptr || rankValue == nullptr || rankValue[0] == '\0' || price < 0 || duration < 0) {

            cout << "Du lieu khong phu hop" << row << endl;
            continue;
        }

        //chuyen kieu du lieu
        string itemName = name;
        string itemType = type;
        char rank = rankValue[0];

        bool isStackable = (itemType == "Consumable");

        ItemInfo info = {id, price, strengthBonus, healthBonus, duration, rank, isStackable};

        //tao object cho vat pham or trang bi
        if (itemType == "Consumable") {
            itemCatalog.push_back(
                new Consumable(info, itemName, 1)
            );
        }
        else if (itemType == "Equipment") {
            itemCatalog.push_back(
                new Equipment(info, itemName, 1)
            );
        }
        else {
            cout << "Loai vat pham chua ton tai trong cua hang " << row << endl;
        }
    }
    return !itemCatalog.empty();
}

void displayPlayerInfo(Player& player) {
    cout << "\n--- Thong Tin Nhan Vat\n";
    cout << "So tien dang co: " << player.getGold() << endl;
    int strengthBonus = player.getCurrentStrength() - player.getBaseStrength();
    int healthBonus = player.getCurrentHealth() - player.getBaseHealth();

    cout << "Suc manh: "<< player.getCurrentStrength()<< " (" << player.getBaseStrength()<< " + " << strengthBonus<< ")"  << endl;

    cout << "Sinh luc: "<< player.getCurrentHealth()<< " (" << player.getBaseHealth()<< " + " << healthBonus<< ")"  << endl;

    cout << "\n--- Cac loai Buff hien dang su dung ---\n";

    const vector<Buff>& buffs = player.getBuffs();

    if (buffs.empty()) {
        cout << "Chua su dung Buff nao\n";
    }
    else {
        for (int i = 0; i < static_cast<int>(buffs.size()); i++) {
            cout << "Ten Buff: " << buffs[i].getName()<< endl;
            cout << "Suc manh tang them: +"<< buffs[i].getStrengthBonus() << endl;
            cout << "Mau tang them: +"<< buffs[i].getHealthBonus() << endl;
            cout << "Thoi gian ton tai: "<< buffs[i].getRemainingTime()<< " giay" << endl;
        }
    }

    cout << "\n--- Tui do cua nguoi choi ---\n";

    Bag& bag = player.getBag();

    cout << "Su dung: "<< bag.getUsedSlots()<< "/" << bag.getMaxSlots() << endl;

    bag.display();

    cout << "---------------\n";
}


void displayItems(const vector<Item*>& items) {
    cout << "\n===================== SHOP =====================\n";

    if (items.empty()) {
        cout << "Cua hang hien khong co vat pham nao!\n";
        return;
    }

    cout << left
         << setw(5)  << "ID"
         << setw(20) << "Name"
         << setw(15) << "Type"
         << setw(8)  << "Rank"
         << setw(12) << "Price"
         << setw(12) << "Strength"
         << setw(12) << "Health"
         << setw(12) << "Duration"
         << '\n';

    for (const Item* item : items) {
        if (item == nullptr) continue;

        const ItemInfo& info = item->getItemInfo();

        cout << left
             << setw(5)  << info.id
             << setw(20) << item->getName()
             << setw(15) << (info.isStackable ? "Consumable" : "Equipment")
             << setw(8)  << info.rank
             << setw(12) << fixed << setprecision(2) << info.price
             << setw(12) << info.strengthBonus
             << setw(12) << info.healthBonus
             << setw(12) << info.duration
             << '\n';
    }
}
void buyItemMenu(Player& player, const vector<Item*>& shopItems, double discountRate) {
    int id;
    int quantity;

    cout << "\n---Mua vat pham ---\n";

    cout << "Nhap ID vat pham: ";
    cin >> id;

    // Tim vat pham theo ID
    Item* selectedItem = nullptr;

    for (Item* item : shopItems) {
        if (item->getItemInfo().id == id) {
            selectedItem = item;
            break;
        }
    }
    if (selectedItem == nullptr) {
        cout << "Khong tim thay vat pham!\n";
        return;
    }
    cout << "Nhap so luong muon mua: ";
    cin >> quantity;
    player.buyItem(*selectedItem, quantity, discountRate);
}

void sellItemMenu(Player& player, double resellRate) {
    player.getBag().display();

    int index, quantity;
    cout << "Nhap vi tri vat pham muon ban: ";
    cin >> index;

    cout << "Nhap so luong muon ban: ";
    cin >> quantity;

    player.sellItem(index, quantity, resellRate);
}
void useItemMenu(Player& player) {
    player.getBag().display();
    int index;
    cout << "Nhap vi tri vat pham muon su dung: ";
    cin >> index;
    player.useItem(index);
}
int main() {

    //load file config
    if (DL_LoadConfig("DataLoader/config.txt") == 0){
        cout << "khong tim thay file!" << endl;
        return 1;
    }

    int initialGold = DL_getValueInt("InitialGold", 1000);
    int baseStrength = DL_getValueInt("BaseStrength", 10);
    int baseHealth = DL_getValueInt("BaseHealth", 100);
    int maxSlots = DL_getValueInt("MaxSlots", 10);
    double discountRate = DL_getValueDouble("DiscountRate", 0.1);
    double resellRate = DL_getValueDouble("ResellRate", 0.5);

    const char* itemFile =DL_getValueString("ItemsFile", "DataLoader/items.txt");

    //load items table
    if (DL_LoadTable(itemFile, '|') == 0) {
        cout << "khong the load file item" << endl;
        DL_DeleteAll();
        return 1;
    }

    //map object item
    vector<Item*> itemCatalog;

    if (!loadItemCatalog(itemCatalog)) {
        cout << "Danh sach rong" << endl;
        DL_DeleteAll();
        return 1;
    }

    //tao player
    Player player(initialGold, baseStrength, baseHealth, maxSlots);
    int choice;
    do {
        cout << "\n---Chuc nang---\n";
        cout << "1. Xem danh sach vat pham\n";
        cout << "2. Xem thong tin nhan vat\n";
        cout << "3. Mua vat pham\n";
        cout << "4. Xem tui do\n";
        cout << "5. Ban vat pham\n";
        cout << "6. Su dung vat pham\n";
        cout << "0. Thoat\n";
        cout << "-----------\n";
        cout << "Nhap lua chon: ";

        cin >> choice;

        switch (choice) {

            case 1:
                displayItems(itemCatalog);
                break;

            case 2:
                displayPlayerInfo(player);
                break;

            case 3:
                buyItemMenu(player, itemCatalog, discountRate);
                break;

            case 4:
                player.getBag().display();
                break;

            case 5:
                sellItemMenu(player, resellRate);
                break;

            case 6:
                useItemMenu(player);
                break;

            case 0:
                cout << "Thoat chuong trinh!\n";
                break;

            default:
                cout << "Lua chon khong hop le!\n";
                break;
        }

    } while (choice != 0);

    // giai phong bo nho itemCatalog
    for (Item* item : itemCatalog) {
        delete item;
    }

    itemCatalog.clear();

    // giai phong DataLoader
    DL_DeleteAll();

    cout << "\nEND" << endl;

    return 0;
}
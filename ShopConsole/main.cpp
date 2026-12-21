#include <iostream>
#include "../DataLoader/include/DataLoader.h"
using namespace std;

int main() {
    if (DL_LoadConfig("DataLoader/config.txt") == 0) {
        cout << "Cannot load config!" << endl;
        return 1;
    }

    int gold = DL_getValueInt("InitialGold", 1);

    double discount = DL_getValueDouble("DiscountRate", 0);

    const char* itemFile =
        DL_getValueString("ItemsFile", "items.txt");

    cout << "Gold: " << gold << endl;
    cout << "Discount: " << discount << endl;
    cout << "Items File: " << itemFile << endl;

    DL_DeleteAll();

    return 0;
}
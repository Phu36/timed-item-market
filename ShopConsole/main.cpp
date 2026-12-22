
#include <iostream>
#include <iomanip>

#include "../DataLoader/include/DataLoader.h"
#include "../TradeRules/include/TradeRules.h"

using namespace std;

int main() {

    // =================================
    // 1. LOAD CONFIG
    // =================================

    if (DL_LoadConfig("DataLoader/config.txt") == 0) {
        cout << "Cannot load config!" << endl;
        return 1;
    }

    int gold = DL_getValueInt("InitialGold", 0);

    double discount = DL_getValueDouble("DiscountRate", 0);

    const char* itemFile =
        DL_getValueString("ItemsFile", "DataLoader/items.txt");

    cout << "========== PLAYER INFO ==========" << endl;

    cout << "Initial Gold: " << gold << endl;
    cout << "Discount Rate: " << discount * 100 << "%" << endl;

    // 2. LOAD TABLE
    // =================================

    if (DL_LoadTable(itemFile, '|') == 0) {
        cout << "Cannot load item table!" << endl;

        DL_DeleteAll();
        return 1;
    }

    cout << "\n========== ITEM TABLE ==========" << endl;

    cout << fixed << setprecision(2);

    // =================================
    // 3. READ TABLE + TRADE RULES
    // =================================

    for (int row = 0; row < DL_getCountRow(); row++) {

        // Lay du lieu tung cot

        const char* itemName =
            DL_getFieldString(row, 0);

        double price =
            DL_getFieldDouble(row, 1, -1);

        int quantity =
            DL_getFieldint(row, 2, 0);

        double resaleRate =
            DL_getFieldDouble(row, 3, -1);

        // Kiem tra du lieu

        if (itemName == nullptr ||
            price < 0 ||
            quantity <= 0 ||
            resaleRate < 0 ||
            resaleRate > 1) {

            cout << "Invalid item at row " << row << endl;
            continue;
        }

        // =================================
        // 4. CALCULATE BUY / SELL PRICE
        // =================================

        double buyPrice =
            TR_BuyPrice(price, quantity, discount);

        double sellPrice =
            TR_SellPrice(price, quantity, resaleRate);

        // =================================
        // 5. DISPLAY RESULT
        // =================================

        cout << "\nItem: " << itemName << endl;

        cout << "Price: " << price << endl;

        cout << "Quantity: " << quantity << endl;

        cout << "Resale Rate: "
             << resaleRate * 100 << "%" << endl;

        cout << "Buy Price: " << buyPrice << endl;

        cout << "Sell Price: " << sellPrice << endl;
    }

    // =================================
    // 6. CLEANUP
    // =================================

    DL_DeleteAll();

    cout << "\n========== END PROGRAM ==========" << endl;

    return 0;
}


#include "Player.h"
#include "TradeRules.h"
#include "Consumable.h"
#include "Equipment.h"
#include <iostream>
using namespace std;

Player::Player(int gold, int baseStrength, int baseHealth, int maxSlots): gold(gold), baseStrength(baseStrength), baseHealth(baseHealth), currentStrength(baseStrength), currentHealth(baseHealth),bag(maxSlots){
}

void Player::addBuff(const Buff& buff) {
    if (buff.getRemainingTime() <= 0) {
        return;
    }

    buffs.push_back(buff);
    recalculateStats();
}


int Player::getGold(){
    return gold;
}

int Player::getBaseStrength(){
    return baseStrength;
}

int Player::getBaseHealth(){
    return baseHealth;
}

int Player::getCurrentStrength(){
    return currentStrength;
}

int Player::getCurrentHealth(){
    return currentHealth;
}

void Player::setGold(int gold) {
    if (gold >= 0) {
        this->gold = gold;
    }
}

//tinh lai chi so nhan vat
void Player::recalculateStats() {
    currentStrength = baseStrength;
    currentHealth = baseHealth;

    for (const Buff& buff : buffs) {
        currentStrength += buff.getStrengthBonus();
        currentHealth += buff.getHealthBonus();
    }
}

//cap nhat thoi gian buff
void Player::updateBuff(int time){
    // if (time <= 0) {
    //     return;
    // }
    // auto it = buffs.begin();
    // while(it != buffs.end()){
    //     int remainingTime = it->getRemainingTime() - time;
    //     if (remainingTime <= 0){
    //         cout << "Buff het thoi gian hieu luc\n";
    //         it = buffs.erase(it);
    //     }
    //     else{
    //         it->setRemainingTime(remainingTime);
    //         ++it;
    //     }
    // }
    // recalculateStats();
}

const vector<Buff>& Player::getBuffs() const {
    return buffs;
}

Bag& Player::getBag() {
    return bag;
}

const Bag& Player::getBag() const {
    return bag;
}

bool Player::buyItem(const Item& item, int quantity, double discountRate){
    if (quantity <= 0) {
        cout << "So luong khong hop le\n";
        return false;
    }

    //tinh tong tien mua
    double totalPrice = TR_BuyPrice(item.getItemInfo().price, quantity, discountRate);

    //kiem tra tien
    if (totalPrice <= 0 || gold < totalPrice) {
        cout << "Khong du so du\n";
        return false;
    }

    //kiem tra cho trong
    if (!bag.hasSpace(item, quantity)) {
        cout << "Tui do khong du cho\n";
        return false;
    }

    Item* newItem = nullptr;
    if (item.getItemInfo().isStackable) {
        newItem = new Consumable(item.getItemInfo(), item.getName(), quantity);
    } else {
        newItem = new Equipment(item.getItemInfo(), item.getName(), quantity);
    }

    //them vat pham vao tui
    if (newItem == nullptr || !bag.addItem(newItem)) {
        return false;
    }

    //tru tien sau khi them thanh cong
    gold -= totalPrice;

    cout << "Mua vat pham thanh cong!\n";
    cout << "Tong tien: " << totalPrice << '\n';
    cout << "Gold con lai: " << gold << '\n';

    return true;
}

bool Player::sellItem(int index, int quantity, double resellRate) {
    Item* item = bag.getItem(index);

    if (item == nullptr) {
        cout << "Vat pham khong hop le\n";
        return false;
    }

    if (quantity <= 0) {
        cout << "So luong khong hop le\n";
        return false;
    }

    if (!item->getItemInfo().isStackable && quantity != 1) {
        cout << "Chi co the ban 1 vat pham\n";
        return false;
    }

    if (quantity > item->getQuantity()) {
        cout << "Khong du vat pham de ban\n";
        return false;
    }

    double sellPrice = TR_SellPrice(item->getItemInfo().price, quantity, resellRate);

    //xoa vat pham
    if (!bag.removeItem(index, quantity)) {
        return false;
    }

    //xo thanh cong thi con tien
    gold += static_cast<int>(sellPrice);

    cout << "Ban vat pham thanh cong!\n";
    cout << "Nhan duoc: " << sellPrice << " gold\n";

    return true;
}

bool Player::useItem(int index) {
    Item* item = bag.getItem(index);

    if (item == nullptr) {
        cout << "Vat pham khong hop le!\n";
        return false;
    }

    //goi ham ao Use
    if (!item->Use()) {
        return false;
    }
    const ItemInfo& info = item->getItemInfo();
    Buff buff(
        item->getName(),
        info.strengthBonus,
        info.healthBonus,
        info.duration
    );
    addBuff(buff);

    //neu Consumable da het so luong thi xoa khoi Bag
    if (info.isStackable) {
        bag.removeItem(index, 1);
    }
    cout << "Da kich hoat hieu ung!\n";

    return true;
}

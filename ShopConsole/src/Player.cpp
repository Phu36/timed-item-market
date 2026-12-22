
#include "Player.h"
#include <iostream>
using namespace std;

Player::Player(int gold, int baseStrength, int baseHealth): gold(gold), baseStrength(baseStrength), baseHealth(baseHealth), currentStrength(baseStrength), currentHealth(baseHealth){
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
    if (time <= 0) {
        return;
    }
    auto it = buffs.begin();
    while(it != buffs.end()){
        int remainingTime = it->getRemainingTime() - time;
        if (remainingTime <= 0){
            cout << "Buff het thoi gian hieu luc\n";
            it = buffs.erase(it);
        }
        else{
            it->setRemainingTime(remainingTime);
            ++it;
        }
    }
    recalculateStats();
}

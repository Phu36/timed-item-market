#include "Buff.h"
#include <algorithm>
#include <cmath>

Buff::Buff(string name, int strengthBonus, int healthBonus, int time) : name(name), strengthBonus(strengthBonus), healthBonus(healthBonus), remainingTime(time)
{
    setRemainingTime(time);
}

void Buff::setRemainingTime(int remainingTime) {
    this->remainingTime = max(0, remainingTime);
    expireTime = chrono::steady_clock::now()+ chrono::seconds(this->remainingTime);
}

int Buff::getRemainingTime() const {
    auto now = chrono::steady_clock::now();

    if (now >= expireTime) {
        return 0;
    }

    auto remaining = chrono::duration<double>(expireTime - now).count();

    return static_cast<int>(ceil(remaining));
}

bool Buff::isExpired() const {
    return chrono::steady_clock::now() >= expireTime;
}

string Buff::getName() const {
    return name;
}

int Buff::getStrengthBonus() const {
    return strengthBonus;
}

int Buff::getHealthBonus() const {
    return healthBonus;
}
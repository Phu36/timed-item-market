#include<Buff.h>

Buff::Buff(int strengthBonus, int healthBonus, int time): strengthBonus(strengthBonus),healthBonus(healthBonus), remainingTime(time){
}

int Buff::getStrengthBonus() const{
    return strengthBonus;
}

int Buff::getHealthBonus() const{
    return healthBonus;
}

int Buff::getRemainingTime() const{
    return remainingTime;
}

void Buff::setRemainingTime(int remainingTime) {
    if (remainingTime >= 0) {
        this->remainingTime = remainingTime;
    }
}

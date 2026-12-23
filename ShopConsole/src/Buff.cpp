#include<Buff.h>
#include <string>
using namespace std;

Buff::Buff(string name, int strengthBonus, int healthBonus, int time): name(name), strengthBonus(strengthBonus),healthBonus(healthBonus), remainingTime(time){
}

string Buff::getName() const {
    return name;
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

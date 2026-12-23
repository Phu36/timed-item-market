#pragma once
#include <string>
using namespace std;

class Buff{
private:
    string name;
    int strengthBonus;
    int healthBonus;
    int remainingTime;
public:
    Buff(string name, int strengthBonus, int healthBonus, int time);
    string getName() const;
    int getStrengthBonus() const;
    int getHealthBonus() const;
    int getRemainingTime() const;

    void setRemainingTime(int remainingTime);
};


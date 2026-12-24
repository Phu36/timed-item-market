#pragma once
#include <string>
#include <chrono>

using namespace std;

class Buff {
private:
    string name;
    int strengthBonus;
    int healthBonus;
    int remainingTime;
    chrono::steady_clock::time_point expireTime;

public:
    Buff(string name, int strengthBonus, int healthBonus, int time);

    string getName() const;
    int getStrengthBonus() const;
    int getHealthBonus() const;
    int getRemainingTime() const;

    bool isExpired() const;

    void setRemainingTime(int remainingTime);
};
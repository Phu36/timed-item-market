#pragma once

class Buff{
private:
    int strengthBonus;
    int healthBonus;
    int remainingTime;
public:
    Buff(int strengthBonus, int healthBonus, int time);
    int getStrengthBonus() const;
    int getHealthBonus() const;
    int getRemainingTime() const;

    void setRemainingTime(int remainingTime);
};


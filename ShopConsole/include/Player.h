#pragma once

#include <vector>
#include "Buff.h"
using namespace std;

class Player {
private:
    int gold;

    int baseStrength;
    int baseHealth;

    int currentStrength;
    int currentHealth;

    vector<Buff> buffs;

public:
    Player(int initialGold, int baseStrength, int baseHealth);

    void addBuff(const Buff& buff);
    void updateBuff(int time);
    void recalculateStats();

    int getGold();
    int getBaseStrength();
    int getBaseHealth();
    int getCurrentStrength();
    int getCurrentHealth();

    void setGold(int gold);
};
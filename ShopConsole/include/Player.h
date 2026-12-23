#pragma once

#include <vector>
#include "Buff.h"
#include "Bag.h"
using namespace std;

class Player {
private:
    int gold;

    int baseStrength;
    int baseHealth;

    int currentStrength;
    int currentHealth;
    Bag bag;

    vector<Buff> buffs;

public:
    Player(int initialGold, int baseStrength, int baseHealth, int maxSlots);

    void addBuff(const Buff& buff);
    void updateBuff(int time);
    void recalculateStats();

    int getGold();
    int getBaseStrength();
    int getBaseHealth();
    int getCurrentStrength();
    int getCurrentHealth();

    void setGold(int gold);
    Bag& getBag();
    const Bag& getBag() const;

    const vector<Buff>& getBuffs() const;

    bool buyItem(const Item& item, int quantity, double discountRate);
    bool sellItem(int index, int quantity, double resellRate);
    bool useItem(int index);
};
#include "../include/TradeRules.h"
#include <iostream>
#include <cmath>

using namespace std;

double TR_BuyPrice(double price, int quantity, double discount){
    if (price < 0 || quantity <= 0 || discount < 0 || discount > 1)
    {
        return 0;
    }
    if (quantity>=5)
    {
        return price*quantity*(1-discount);
    }
    
    return price*quantity;
    
}

double TR_SellPrice(double price, int quantity, double reSale){
    if (price < 0 || quantity <= 0 || reSale < 0 || reSale > 1)
    {
        return 0;
    }
    return price*quantity*reSale;
    
}

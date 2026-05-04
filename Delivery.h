#pragma once
#pragma once
#include <string>
#include <iostream>
#include "Exceptions.h"

using namespace std;

class Delivery {
private:
    int deliveryId;
    string address;
    double deliveryFee;
    string status;
public:
    Delivery(int id, string addr, double fee);
    double getFee() const;
    void displayDeliveryInfo() const;
};
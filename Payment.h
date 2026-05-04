#pragma once
#pragma once
#include <string>
#include <iostream>
#include "Exceptions.h"

using namespace std;

class Payment {
protected:
    int paymentId;
    double amount;
public:
    Payment(int id, double amt);
    virtual ~Payment() {}
    virtual void pay() const = 0;
};

class CashPayment : public Payment {
public:
    CashPayment(int id, double amt);
    void pay() const override;
};

class CardPayment : public Payment {
private:
    string cardNumber;
public:
    CardPayment(int id, double amt, string cardNum);
    bool validateCard() const;
    void pay() const override;
};
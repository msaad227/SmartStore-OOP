#pragma once
#include <string>
#include <iostream>

using namespace std;

class Customer {
protected:
    int customerId;
    string name;
    string phone;
public:
    Customer(int id, string n, string p);
    virtual ~Customer() {}

    virtual void display() const;
    virtual double calculateDiscount(double subtotal) const = 0;
    string getName() const;
};

class RegularCustomer : public Customer {
public:
    RegularCustomer(int id, string n, string p);
    void display() const override;
    double calculateDiscount(double subtotal) const override;
};

class PremiumCustomer : public Customer {
private:
    double discountRate;
public:
    PremiumCustomer(int id, string n, string p, double discount);
    void display() const override;
    double calculateDiscount(double subtotal) const override;
}; 

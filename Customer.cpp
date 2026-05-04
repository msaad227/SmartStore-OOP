#include "Customer.h"

Customer::Customer(int id, string n, string p) : customerId(id), name(n), phone(p) {}

void Customer::display() const {
    cout << "Customer Name: " << name << " | Phone: " << phone;
}

string Customer::getName() const {
    return name;
}

RegularCustomer::RegularCustomer(int id, string n, string p) : Customer(id, n, p) {}

void RegularCustomer::display() const {
    Customer::display();
    cout << " (Type: Regular)" << endl;
}

double RegularCustomer::calculateDiscount(double subtotal) const {
    return 0.0;
}

PremiumCustomer::PremiumCustomer(int id, string n, string p, double discount)
    : Customer(id, n, p), discountRate(discount) {
}

void PremiumCustomer::display() const {
    Customer::display();
    cout << " (Type: Premium | Discount: " << (discountRate * 100) << "%)" << endl;
}

double PremiumCustomer::calculateDiscount(double subtotal) const {
    return subtotal * discountRate;
}
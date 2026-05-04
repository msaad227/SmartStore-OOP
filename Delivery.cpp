#include "Delivery.h"

Delivery::Delivery(int id, string addr, double fee) : deliveryId(id), address(addr), deliveryFee(fee), status("Pending") {
    if (fee < 0) {
        throw InvalidTransactionException("Invalid Data: Delivery fee cannot be negative.");
    }
}

double Delivery::getFee() const {
    return deliveryFee;
}

void Delivery::displayDeliveryInfo() const {
    cout << "Delivery to: " << address << " | Status: " << status << endl;
}
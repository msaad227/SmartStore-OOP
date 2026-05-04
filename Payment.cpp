#include "Payment.h"

Payment::Payment(int id, double amt) : paymentId(id), amount(amt) {}

CashPayment::CashPayment(int id, double amt) : Payment(id, amt) {}

void CashPayment::pay() const {
    cout << "Payment Method: Cash | Amount Paid: $" << amount << endl;
}

CardPayment::CardPayment(int id, double amt, string cardNum) : Payment(id, amt), cardNumber(cardNum) {
    if (!validateCard()) {
        throw InvalidTransactionException("Invalid Payment Data: Card number must be exactly 16 digits.");
    }
}

bool CardPayment::validateCard() const {
    return cardNumber.length() == 16;
}

void CardPayment::pay() const {
    cout << "Payment Method: Credit Card ending in ****" << cardNumber.substr(12)
        << " | Amount Paid: $" << amount << endl;
}
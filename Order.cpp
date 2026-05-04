#include "Order.h"

// --- OrderItem Implementation ---
OrderItem::OrderItem(Product* p, int qty) : product(p), quantity(qty) {
    if (qty <= 0) {
        throw InvalidTransactionException("Invalid Quantity: Must be greater than 0.");
    }
    product->reduceQuantity(qty);
    priceAtPurchase = product->getPrice();
}

double OrderItem::calculateSubtotal() const {
    return quantity * priceAtPurchase;
}

void OrderItem::displayItem() const {
    cout << "- " << product->getName() << " (Qty: " << quantity << ") @ $"
        << priceAtPurchase << " = $" << calculateSubtotal() << endl;
}

// --- Order Implementation ---
Order::Order(int id, string date, Customer* cust)
    : orderId(id), orderDate(date), status("New"), customer(cust), payment(nullptr), delivery(nullptr) {
}

Order::~Order() {
    delete payment;
    delete delivery;
}

void Order::addItem(Product* p, int qty) {
    items.push_back(OrderItem(p, qty));
}

void Order::setPayment(Payment* p) {
    payment = p;
}

void Order::setDelivery(Delivery* d) {
    delivery = d;
}

double Order::calculateTotal() const {
    double subtotal = 0.0;
    for (const auto& item : items) {
        subtotal += item.calculateSubtotal();
    }
    double discount = customer->calculateDiscount(subtotal);
    double fee = (delivery != nullptr) ? delivery->getFee() : 0.0;

    return subtotal - discount + fee;
}

void Order::printInvoice() const {
    double subtotal = 0.0;
    for (const auto& item : items) {
        subtotal += item.calculateSubtotal();
    }
    double discount = customer->calculateDiscount(subtotal);
    double fee = (delivery != nullptr) ? delivery->getFee() : 0.0;
    double finalTotal = calculateTotal();

    cout << "\n=========================================\n";
    cout << "               INVOICE #" << orderId << "\n";
    cout << "=========================================\n";
    cout << "Date: " << orderDate << " | Status: " << status << "\n";
    customer->display();
    cout << "-----------------------------------------\n";
    cout << "Items Ordered:\n";
    for (const auto& item : items) {
        item.displayItem();
    }
    cout << "-----------------------------------------\n";
    cout << fixed << setprecision(2);
    cout << "Subtotal:      $" << subtotal << "\n";
    cout << "Discount:     -$" << discount << "\n";

    if (delivery) {
        cout << "Delivery Fee:  $" << fee << "\n";
        delivery->displayDeliveryInfo();
    }
    else {
        cout << "Delivery:      Pickup (No Fee)\n";
    }

    cout << "-----------------------------------------\n";
    cout << "Final Total:   $" << finalTotal << "\n";
    cout << "-----------------------------------------\n";

    if (payment) {
        payment->pay();
    }
    else {
        cout << "Payment Status: Pending\n";
    }
    cout << "=========================================\n";
}
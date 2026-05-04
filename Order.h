#pragma once
#include <string>
#include <vector>
#include <iostream>
#include <iomanip>
#include "Product_Dummy.h" 
#include "Customer.h"
#include "Payment.h"
#include "Delivery.h"
#include "Exceptions.h"

using namespace std;

class OrderItem {
private:
    Product* product;
    int quantity;
    double priceAtPurchase;
public:
    OrderItem(Product* p, int qty);
    double calculateSubtotal() const;
    void displayItem() const;
};

class Order {
private:
    int orderId;
    string orderDate;
    string status;
    Customer* customer;
    Payment* payment;
    Delivery* delivery;
    vector<OrderItem> items;

public:
    Order(int id, string date, Customer* cust);
    ~Order();

    void addItem(Product* p, int qty);
    void setPayment(Payment* p);
    void setDelivery(Delivery* d);
    double calculateTotal() const;
    void printInvoice() const;
};
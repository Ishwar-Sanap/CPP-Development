// The Facade Design Pattern is a structural design pattern that provides a simple, unified interface to a complex subsystem consisting of multiple classes or operations.

// Instead of the client interacting with multiple subsystem classes, it interacts with a single Facade class.
#include <iostream>
using namespace std;

class Invetory
{
public:
    void checkStock()
    {
        cout << "Cheking stock..\n";
    }
};

class Payment
{
public:
    void process()
    {
        cout << "processing payment..\n";
    }
};

class Notification
{
public:
    void sendConfirmation()
    {
        cout << "sending order confirm notification..\n";
    }
};

class Shipping
{
public:
    void scheduleDelivery()
    {
        cout << "Scheduling delivery...\n";
    }
};

class OrderFacade
{
private:
    Invetory inventory;
    Payment payment;
    Shipping shipping;
    Notification notification;

public:
    void placeOrder()
    {
        inventory.checkStock();
        payment.process();
        shipping.scheduleDelivery();
        notification.sendConfirmation();
    }
};
int main()
{
    // without facade
    /*
    Problem: The client knows about all subsystem classes and is responsible for coordinating them.
    If the order-processing workflow changes, client code may also need to change.
    */
    // Invetory inventory;
    // Payment payment;
    // Shipping shipping;
    // Notification notification;

    // inventory.checkStock();
    // payment.process();
    // shipping.scheduleDelivery();
    // notification.sendConfirmation();

    //with facade
    // Instead of calling four subsystem classes, the client makes one call:
    // order.placeOrder();
    // The Facade handles the internal coordination.
    // Important: This is a simplified demonstration. A real order-processing system would also handle stock availability, payment failures, and transaction consistency.
    OrderFacade order;
    order.placeOrder();

    return 0;
}

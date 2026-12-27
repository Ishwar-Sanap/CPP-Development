#include <iostream>
using namespace std;

/*
Use Simple Factory when:
- You have a small number of product types.
- Object creation is straightforward.
- One central place can reasonably manage creation logic.
- You don't need different factory implementations or extensible creation workflows.

Use Factory Method when:
- Different subclasses or modules should control object creation.
- New implementations should be introduced without modifying existing creators.
- Object creation is part of an extensible workflow.
- Different application components need different creation strategies.

Why do we need Factory Method when Simple Factory can do the same thing?
"Simple Factory is sufficient for many applications. It centralizes object creation and selects the concrete implementation based on some input, usually using conditional statements.

However, as the application grows, adding new implementations requires modifying the central factory.

Factory Method addresses this by delegating object creation to subclasses. Each concrete creator implements its own creation logic.

This supports extensibility and follows the Open/Closed Principle more naturally, although it introduces additional classes and complexity.
*/

// ====================== Simple Factory ======================
//STEP1: Abstract product
class Vehicle
{
public:
    virtual ~Vehicle() = default;
    virtual void run() = 0;
};

//STEP2: Concreate products
class Bike : public Vehicle
{
public:
    void run() override
    {
        std::cout << "Runnnig bike...\n";
    }
};
class Car : public Vehicle
{
public:
    void run() override
    {
        std::cout << "Runnnig car...\n";
    }
};
class Truck : public Vehicle
{
public:
    void run() override
    {
        std::cout << "Runnnig truck...\n";
    }
};

//STEP3: Factory class
// single class manages object creation
class VehicleFactory
{
public:
    static Vehicle *getVehicleObject(const string &type)
    {
        if (type == "Bike")
            return new Bike();

        else if (type == "Car")
            return new Car;

        else if (type == "Truck")
            return new Truck;

        else
            return nullptr;
    }
};

// ====================== Factory Method ======================
// step1:  Abstract product
class Notification
{
public:
    virtual ~Notification() = default;
    virtual void send() = 0;
};

// step2: concreat products
class EmailNotification : public Notification
{
public:
    void send() override
    {
        cout << "Sending email notification...\n";
    }
};
class SMSNotification : public Notification
{
public:
    void send() override
    {
        cout << "Sending sms notification...\n";
    }
};

// step3: Abstract factory
class NotificationFactory
{
public:
    virtual Notification *create() = 0;
    virtual ~NotificationFactory() = default;
};

// step4: concrete factory
class EmailCreator : public NotificationFactory
{
public:
    Notification *create() override
    {
        return new EmailNotification();
    }
};
class SMSCreator : public NotificationFactory
{
public:
    Notification *create() override
    {
        return new SMSNotification();
    }
};

int main()
{
    Vehicle *bike = VehicleFactory::getVehicleObject("Bike");
    bike->run();
    delete bike;

    NotificationFactory *factory = new EmailCreator();
    Notification *email = factory->create();
    email->send();

    delete email;
    delete factory;

    return 0;
}
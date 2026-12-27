#include <iostream>
#include <memory>
using namespace std;

// The Adapter Design Pattern is a structural design pattern used when two interfaces are incompatible, but you want them to work together without modifying their existing code.

// Incompatiable interface
class LegecyPayment
{
public:
    virtual void send(int amount, bool &status) = 0;
    virtual ~LegecyPayment() = default;
};

class NetBaking : public LegecyPayment
{
public:
    void send(int amount, bool &status) override
    {
        if (status == true)
            throw invalid_argument("Invalid status");

        cout << "Send " << amount << " Rs. through NetBaking\n";
        status = true;
    }
};

// Current Interface
class Payment
{
public:
    virtual bool pay(int amount) = 0;
    virtual ~Payment() = default;
};

class UPIPayment : public Payment
{
public:
    bool pay(int amount) override
    {
        cout << "Paied " << amount << " Rs. through UPI\n";
        return true;
    }
};

class PaymentAdapter : public Payment
{
private:
    unique_ptr<LegecyPayment> m_ptr;

public:
    PaymentAdapter(unique_ptr<LegecyPayment> ptr) : m_ptr(move(ptr))
    {
    }
    bool pay(int amount) override
    {
        bool status = false;
        m_ptr->send(amount, status);
        return status;
    }
};

int main()
{
    bool status = false;
    // Legecy or third party working independantly
    unique_ptr<LegecyPayment> legecyNetBanking = make_unique<NetBaking>();
    legecyNetBanking->send(500, status);

    // It also working independatnly
    unique_ptr<Payment> ptr = make_unique<UPIPayment>();
    ptr->pay(200);

    // Now we want to integrate legecy or third party payment method into current Interface. and adpater helps to do that
    unique_ptr<Payment> ptr2 = make_unique<PaymentAdapter>(move(legecyNetBanking));
    ptr2->pay(1000);

    return 0;
}
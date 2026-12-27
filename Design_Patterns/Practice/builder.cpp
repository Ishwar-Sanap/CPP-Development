#include <iostream>
using namespace std;

// The Builder Design Pattern is a creational design pattern used to construct complex objects step by step.

// It is particularly useful when an object has many constructor parameters, including optional ones. Passing numerous parameters directly to a constructor can make the code difficult to read, maintain, and understand.

// The Builder Pattern solves this problem by allowing us to configure an object using meaningful methods and then construct it

class User
{
private:
    string name;
    string email;
    string address;
    int age;

public:
    User(const string &name, const string &email, const string &address, int age) : name(name), email(email), address(address), age(age)
    {
    }
    void display() const
    {
        cout << "Name: " << name << '\n';
        cout << "Age: " << age << '\n';
        cout << "Email: " << email << '\n';
        cout << "Address: " << address << '\n';
    }
};

class Builder
{
private:
    string name;
    string email;
    string address;
    int age;

public:
    Builder &setName(const string &name)
    {
        this->name = name;
        return *this;
    }
    Builder &setEmail(const string &email)
    {
        this->email = email;
        return *this;
    }
    Builder &setAddress(const string &address)
    {
        this->address = address;
        return *this;
    }
    Builder &setAge(int age)
    {
        this->age = age;
        return *this;
    }

    User build()
    {
        return User(name, email, address, age);
    }
};
int main()
{

    User u1 = Builder().setName("Ishwar").setEmail("ishwar@gamil.com").setAddress("pune").setAge(25).build();
    // Temporary Builder Is Destroyed after the statement completes, The constructed User object remains available.
    u1.display();
    return 0;
}
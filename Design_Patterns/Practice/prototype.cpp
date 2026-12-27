#include <iostream>
using namespace std;

// It provides the clone method to create copy of object.

class Shape
{
public:
    virtual Shape *clone() = 0;
    virtual float getArea() = 0;
};

class Circle : public Shape
{
public:
    float radius;
    Circle(float r) : radius(r) {}

    float getArea() override { return 3.14 * radius * radius; }

    Shape *clone() override
    {
        return new Circle(radius);
    }
};

int main()
{
    Shape *ptr = new Circle(2.5);
    cout << ptr->getArea() << endl;

    // Shape *ptr2 = ptr; // pointing to same object
    Shape *ptr2 = ptr->clone(); // created new copy of object

    cout << ptr2->getArea() << endl;

    delete ptr;
    delete ptr2;

    return 0;
}
#include <iostream>
#include <memory>
#include <vector>
using namespace std;

void passByRef(unique_ptr<int> &p)
{
    *p = 88;
    cout << "Pointer p value in passByRef : " << *p << endl;
}

void passByValue(unique_ptr<int> p)
{
    cout << "Pointer p value in passByValue : " << *p << endl;
}

void passByRef(shared_ptr<int> &p)
{
    *p = 88;
    cout << "In Function passByRef use_count " << p.use_count() << endl;
    cout << "shared_ptr p value in passByRef : " << *p << endl;
}

void passByValue(shared_ptr<int> p)
{
    cout << "In Function passByValue use_count " << p.use_count() << endl;
    cout << "shared_ptr p value in passByValue : " << *p << endl;
}

void funWithUniquePtr()
{
    // 1. Basic creation
    unique_ptr<int> p1(new int(12));
    // or
    unique_ptr<int> p2(make_unique<int>(22)); // Most Preferred way
    // or
    unique_ptr<int> p3 = make_unique<int>(33); // Allowed since make_unique<int>() return unique_ptr
    // unique_ptr<int>p4 = new int(23); NA (since row pointer ownership can't be assigned to unique_ptr)
    cout << *p2 << endl;

    // 2. Transfer ownership
    // p1 = p2;   NA  // pointer can't be re-assigned
    // unique_ptr<int> p4 = p3; // NA   for unique resource can't have multiple owners
    unique_ptr<int> p4 = move(p3); // Allowed since p3 is no longer owner of that resource
    cout << *p4 << endl;
    // After ownership transfer p3 becomes nullptr
    if (!p3)
        cout << "p3 is nullptr" << endl;

    // 3. Function ownership
    passByRef(p4);
    passByValue(move(p4)); // Pass-by-value normally requires copying, but unique_ptr is non-copyable because it must have a single owner. Therefore, we use std::move() to transfer ownership to the function.

    // 4. unique_ptr and arrays
    // int *arr3 = new int[5]; //row pointer
    // Don't use new[] manually.
    unique_ptr<int[]> arr = make_unique<int[]>(5); // Integers cha array
    for (int i = 0; i < 5; i++)
    {
        arr[i] = i + 1;
    }

    for (int i = 0; i < 5; i++)
    {
        cout << arr[i] << " ";
    }
    cout << endl;

    // 2D array using unique_ptr //unique_ptr cha array
    int rows = 3, cols = 4;
    unique_ptr<unique_ptr<int[]>[]> grid = make_unique<unique_ptr<int[]>[]>(rows);
    /*
    How to visualize it
    grid
    │
    ├── unique_ptr → [ row 0 ] → [ ][ ][ ][ ]
    │
    ├── unique_ptr → [ row 1 ] → [ ][ ][ ][ ]
    │
    └── unique_ptr → [ row 2 ] → [ ][ ][ ][ ]
    */
    for (int i = 0; i < rows; i++)
    {
        grid[i] = make_unique<int[]>(cols);
    }

    grid[0][0] = 1;
    grid[0][1] = 2;
    grid[0][2] = 3;
    grid[0][3] = 4;

    cout << grid[0][3] << endl;
}

void funWithSharedPtr()
{
    // Multiple owners
    shared_ptr<int> p1 = make_shared<int>(10);
    shared_ptr<int> p2 = p1;

    // Pointer p1 and p2 both points to same resource(10)
    // If *this owns a pointer, return the number of owners, otherwise zero
    cout << p1.use_count() << endl; // 2
    cout << p2.use_count() << endl; // 2

    {
        shared_ptr<int> p3 = p2;        // p3 is also owing that resource(10)
        *p3 = 21;                       // can modify the resource value
        cout << p3.use_count() << endl; // 3
    } // after the block executes p3 is destroy so use_count of that resorce is decresed
    // only when use_count() becomes zero, no one is owning that resource then only that resource is released..
    cout << p2.use_count() << endl; // 2

    p2.reset(); // p2 is no longer owning

    cout << p1.use_count() << endl;
    cout << *p1 << endl; // 21

    // Function with shared_ptr
    passByValue(p1); // In passby value copy of object is crated, so function input parameter also becomes owner of resource and it increase the use_count() inside function, when function block is executed that owner is destroyed
    cout << p1.use_count() << endl;

    passByRef(p1); // same owner is passed to function since, no extra owners so use_count() remains same
}

void funWithWeakPtr()
{
    /*
    weak_ptr
    A non-owning observer for a pointer owned by a shared_ptr
    A weak_ptr provides a safe alternative to a raw pointer when you want a non-owning reference to an object that is managed by a shared_ptr.
    Unlike a raw pointer, a weak_ptr can be converted to a new shared_ptr that shares ownership with every other shared_ptr that already owns the pointer. In other words you can upgrade from a non-owning "weak" reference to an owning shared_ptr, without having access to any of the existing shared_ptr objects.
    Also unlike a raw pointer, a weak_ptr does not become "dangling" after the object it points to has been destroyed. Instead, a weak_ptr becomes _expired_ and can no longer be converted to a shared_ptr that owns the freed pointer, so you cannot accidentally access the pointed-to object after it has been destroyed.
    */

    shared_ptr<int> p1 = make_shared<int>(11);
    weak_ptr<int> wk = p1; // it's doesn't own resources so use_count is not increased
    cout << p1.use_count() << endl;

    // We can't access resources directly using weak_ptr we have to convert it into shared_ptr
    //  accessing p1 resource using weak pointer
    if (!wk.expired())
    {
        shared_ptr<int> s1 = wk.lock();
        cout << *s1 << endl;
    }

    p1.reset(); // after reset use_count() decrease. since count() becomes zero resource is also released

    // accessing p1 resource using weak pointer
    if (!wk.expired())
    {
        shared_ptr<int> s1 = wk.lock();
        cout << *s1 << endl;
    }
    else
    {
        cout << "Failed to get resource. (already deleted)" << endl;
    }

    // Weak_ptr generally used to break the cyclic referece issue
}

class Animal
{
public:
    virtual void speak() = 0;
    virtual ~Animal() = default;
};

class Dog : public Animal
{
public:
    void speak() override
    {
        cout << "Bow bow.." << endl;
    }

    ~Dog()
    {
        cout << "Dog destructor" << endl;
    }
};
class Cat : public Animal
{
public:
    void speak() override
    {
        cout << "Meow meow.." << endl;
    }
    ~Cat()
    {
        cout << "Cat destructor" << endl;
    }
};

class Shape
{
public:
    Shape()
    {
    }

    virtual double getArea() = 0;
    virtual void shapeDetails()
    {
        cout << "Shape details, Area is :" << getArea() << endl;
    }
    virtual ~Shape()
    {
        cout << "Shape destructor" << endl;
    }
    void show()
    {
        cout << "It's shape" << endl;
    }
};

class Circle : public Shape
{
    double radius;

public:
    Circle(double r) : radius(r)
    {
    }

    double getArea() override
    {
        return 3.14 * radius * radius;
    }

    void shapeDetails() override
    {
        cout << "Circle area is: " << getArea() << endl;
    }

    ~Circle()
    {
        cout << "Circle Destructor" << endl;
    }
};
class Reactangle : public Shape
{
    double width;
    double height;

public:
    Reactangle(double w, double h) : width(w), height(h)
    {
    }

    double getArea() override
    {
        return width * height;
    }

    void shapeDetails() override
    {
        cout << "Reactangle area is: " << getArea() << endl;
    }

    ~Reactangle()
    {
        cout << "Reactangle Destructor" << endl;
    }
};

int main()
{
    // funWithUniquePtr();
    // funWithSharedPtr();
    // funWithWeakPtr();

    unique_ptr<Animal> animal1 = make_unique<Cat>();
    animal1->speak();

    {

        vector<unique_ptr<Animal>> animals;
        animals.push_back(make_unique<Cat>());
        animals.push_back(make_unique<Dog>());
        animals.push_back(make_unique<Cat>());

        for (auto &animal : animals)
        {
            animal->speak();
        }
    }

    cout << "After vector is desroyed it's stored animals also destroyed.." << endl;

    // Shape* ptr  = new Circle("Circle", 2.1);
    Shape *ptr = new Reactangle(3, 4);
    //// some function updates the ptr based on some conditions at runtime it  will decide which object to create
    ptr->shapeDetails();

    Shape *ptr2 = new Reactangle(4, 5);
    ptr2->shapeDetails();
    ptr2->show();
    
    delete ptr;
    delete ptr2;

    return 0;
}
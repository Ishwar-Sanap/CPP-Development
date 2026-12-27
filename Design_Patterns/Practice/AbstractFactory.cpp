#include <iostream>
using namespace std;

/*
Abstract Factory provides an interface for creating families of related objects without specifying their concrete classes


Pattern Components:
Component	            Your Implementation
1)Abstract Products	    Button, Checkbox
2)Concrete Products	    WindowsButton, WindowsCheckbox, LinuxButton, LinuxCheckbox
3)Abstract Factory	    GUIFactory
4)Concrete Factories	WindowGUIFactory, LinuxGUIFactory
5)Client	main()

IMP
Why is this Abstract Factory and not Factory Method?

Because your factory creates an entire family of related products, rather than exposing a single product-creation method.
Each concrete factory implements both methods to create platform-specific products.

WindowsGUIFactory
    → WindowsButton
    → WindowsCheckbox
 
LinuxGUIFactory
    → LinuxButton
    → LinuxCheckbox
The client works with the abstract interfaces and does not need to know the concrete product classes.

*/
class Button
{
public:
    virtual void render() = 0;
    virtual ~Button() = default;
};
class Checkbox
{
public:
    virtual void render() = 0;
    virtual ~Checkbox() = default;
};

class WindowsButton : public Button
{
public:
    void render() override
    {
        cout << "Render windows button...\n";
    }
};
class WindowsCheckbox : public Checkbox
{
public:
    void render() override
    {
        cout << "Render windows checkbox...\n";
    }
};
class LinuxButton : public Button
{
public:
    void render() override
    {
        cout << "Render Linux button...\n";
    }
};
class LinuxCheckbox : public Checkbox
{
public:
    void render() override
    {
        cout << "Render Linux checkbox...\n";
    }
};

class GUIFactory
{
public:
    virtual ~GUIFactory() = default;
    virtual Button *createButton() = 0;
    virtual Checkbox *createCheckbox() = 0;
};

class WindowGUIFactory : public GUIFactory
{
public:
    Button *createButton() override
    {
        return new WindowsButton();
    }
    Checkbox *createCheckbox() override
    {
        return new WindowsCheckbox();
    }
};
class LinuxGUIFactory : public GUIFactory
{
public:
    Button *createButton() override
    {
        return new LinuxButton();
    }
    Checkbox *createCheckbox() override
    {
        return new LinuxCheckbox();
    }
};

int main()
{
    GUIFactory *winfactory = new WindowGUIFactory();
    Button *btn = winfactory->createButton();
    Checkbox *chk = winfactory->createCheckbox();
    btn->render();
    chk->render();

    GUIFactory *linuxfactory = new LinuxGUIFactory();
    Button *btnL = linuxfactory->createButton();
    Checkbox *chkL = linuxfactory->createCheckbox();
    btnL->render();
    chkL->render();

    delete btn;
    delete chk;
    delete winfactory;

    delete btnL;
    delete chkL;
    delete linuxfactory;

    return 0;
}
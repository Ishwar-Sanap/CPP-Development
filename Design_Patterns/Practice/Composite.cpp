#include <iostream>
#include <vector>
using namespace std;

// Composite:
/*
    The Composite Design Pattern is a structural design pattern used when we want to treat individual objects and groups of objects uniformly.
    It is especially useful when objects form a tree-like hierarchy.

*/

class UIComponent
{
public:
    virtual void render() = 0;
    virtual ~UIComponent() = default;
};
class CheckBox : public UIComponent
{
public:
    void render() override
    {
        cout << "Render checkbox\n";
    }
};

class Button : public UIComponent
{
public:
    void render() override
    {
        cout << "Render Button\n";
    }
};

class Panel : public UIComponent
{
private:
    vector<UIComponent *> m_vectComponent;

public:
    void addComponent(UIComponent *component)
    {
        m_vectComponent.push_back(component);
    }
    void render() override
    {
        cout << "Rendering panel..\n";

        for (auto it : m_vectComponent)
        {
            it->render();
        }
    }
};

int main()
{
    Button b1;
    CheckBox ch1;
    Button b2;

    Panel p1;
    p1.addComponent(&b1);
    p1.addComponent(&ch1);
    p1.addComponent(&b2);
    
    /*
        Now a panel can contain buttons, textboxes, and other panels.
        Practical application: GUI libraries commonly use hierarchical widget structures. Composite is a useful way to model rendering, visibility, and event propagation across nested UI components.
    */

    // b1.render();  Individual object 
    p1.render(); // group of objects

    //both are treated uniformly. so client don't know whether they working on individual object or group of object.

    return 0;
}
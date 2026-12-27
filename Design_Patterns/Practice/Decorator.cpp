#include <iostream>
using namespace std;

// Decorator: Adds functionality to existing  object without changing the class/interface.

/*

In your Decorator Design Pattern, both inheritance and composition serve different purposes, and both are important.

The key idea is:

Inheritance: Ensures the decorator has the same interface as the original object.
Composition: Allows the decorator to wrap another object and extend its behavior.

Inheritance establishes an IS-A relationship.
It means:
A TextDecorator IS-A TextView.
Therefore, wherever a TextView is expected, you can pass a concrete decorator.

Composition/Association
This establishes a HAS-A relationship.
It means:
A TextDecorator HAS-A reference or pointer to another TextView.

Without the inner pointer, the decorator wouldn't know which object it should decorate.

Purpose: Wrapping an existing object and extending its behavior.
Technically, because your code stores a non-owning pointer, this is more precisely an association. In design-pattern discussions, it's commonly described as composition.
*/
class TextView
{
public:
    virtual void render() = 0;
    virtual ~TextView() = default;
};

class PlainText : public TextView
{
    string text;

public:
    PlainText(const string &text) : text(text)
    {
    }
    void render() override
    {
        cout << text;
    }
};

// Abstract decorator
class TextDecorator : public TextView
{
protected:
    TextView *inner;

public:
    TextDecorator(TextView *ptr) : inner(ptr)
    {
    }
};

// Concreat decorator
class BoldDecorator : public TextDecorator
{
public:
    BoldDecorator(TextView *ptr) : TextDecorator(ptr) {}
    void render() override
    {
        cout << "<b>";
        inner->render();
        cout << "</b>";
    }
};
class ItalicDecorator : public TextDecorator
{
public:
    ItalicDecorator(TextView *ptr) : TextDecorator(ptr) {}
    void render() override
    {
        cout << "<i>";
        inner->render();
        cout << "</i>";
    }
};
int main()
{
    PlainText text("Hello World");
    text.render();

    cout << endl;

    BoldDecorator bold(&text);
    bold.render();
    cout << endl;

    ItalicDecorator italic(&bold);
    italic.render();
    cout << endl;

    TextView *text2 = new BoldDecorator(new PlainText("Avengers: Doomsday"));
    text2->render();
    cout << endl;

    /*
    Complete execution order

    The construction sequence is:

    Allocate memory for PlainText.
    Construct its TextView base.
    Construct its text member.
    Execute PlainText constructor body.
    Allocate memory for BoldDecorator.
    Construct its TextView base through TextDecorator.
    Initialize TextDecorator::inner with the PlainText pointer.
    Execute TextDecorator constructor body.
    Execute BoldDecorator constructor body.
    Return the BoldDecorator* and convert it to TextView*.
    Store that pointer in text2.

    Then, during rendering:

    text2->render() dispatches to BoldDecorator::render().
    Print <b>.
    inner->render() dispatches to PlainText::render().
    Print Avengers: Doomsday.
    Print </b>.
    
    */


    return 0;
}
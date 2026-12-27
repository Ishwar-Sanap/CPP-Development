#include <iostream>
#include <vector>
using namespace std;

class Image
{
public:
    virtual void display() = 0;
    virtual ~Image() = default;
};

class RealImage : public Image
{
    string name;

public:
    RealImage(const string &name) : name(name)
    {
        cout << "Loading image: " << name << endl;
    }
    void display() override
    {
        cout << "Displying image: " << name << endl;
    }
};
class ProxyImage : public Image
{
    string name;
    Image *ptr;

public:
    ProxyImage(const string &name) : name(name)
    {
    }
    void display() override
    {
        if (!ptr)
            ptr = new RealImage(name);
        ptr->display();
    }

    ~ProxyImage()
    {
        delete ptr;
        ptr = nullptr;
    }
};
int main()
{
    ProxyImage image("test.png");
    image.display();  // only once loading happens after that subsequent call uses same loaded image.
    image.display();

    return 0;
}
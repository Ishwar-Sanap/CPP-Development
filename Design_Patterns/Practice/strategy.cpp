#include <iostream>
#include <unordered_set>
#include <vector>
using namespace std;

/*

Real-world example: Navigation application

Consider Google Maps.

You want to travel from Pune to Mumbai.

There are multiple ways to calculate a route:

Car: Find the fastest driving route.
Bike: Find a suitable two-wheeler route.
Walking: Find a pedestrian-friendly route.

The main navigation application remains the same, but the route calculation algorithm changes based on the selected transportation mode.

This is where the Strategy Pattern is useful.

Problem Without Strategy Pattern

Consider a navigation system:

class Navigation {
public:
    void calculateRoute(string mode) {
        if (mode == "car") {
            cout << "Calculating car route\n";
        }
        else if (mode == "bike") {
            cout << "Calculating bike route\n";
        }
        else if (mode == "walking") {
            cout << "Calculating walking route\n";
        }
    }
};
Problems

1. Violates Open/Closed Principle
Whenever a new transportation mode is introduced, we must modify Navigation.

2. Too many conditional statements
As algorithms increase, the conditional logic becomes complicated.

3. Tight coupling
The navigation class contains the implementation details of every route calculation algorithm.

4. Difficult to test
Testing individual route calculation algorithms becomes less convenient.

Solution: Strategy Pattern

Separate each route calculation algorithm into its own class.
*/

class RouteStrategy
{
public:
    virtual void findBestRoute() = 0;
    virtual ~RouteStrategy() = default;
};

class CarRoute : public RouteStrategy
{
public:
    void findBestRoute() override
    {
        cout << "Finding best rotue for car\n";
    }
};

class BikRoute : public RouteStrategy
{
public:
    void findBestRoute() override
    {
        cout << "Finding best rotue for bike\n";
    }
};

class Navigation
{
    RouteStrategy *m_strtegy{};

public:
    void setRouteStrategy(RouteStrategy *strategy)
    {
        if (!strategy)
            throw invalid_argument("Inalid strategy");
        m_strtegy = strategy;
    }

    void navigate()
    {
        if (!m_strtegy)
            throw invalid_argument("Inalid strategy");

        m_strtegy->findBestRoute();
    }
};

int main()
{

    // Key observation: We changed the behavior of Navigation at runtime without changing its implementation.
    Navigation nav;
    CarRoute car;
    BikRoute bike;
    nav.setRouteStrategy(&car);
    nav.navigate();

    nav.setRouteStrategy(&bike);
    nav.navigate();

    return 0;
}
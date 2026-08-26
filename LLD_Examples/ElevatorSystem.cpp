#include <bits/stdc++.h>
using namespace std;

/*

Designing an Elevator System
Requirements:
- The elevator system should consist of multiple elevators serving multiple floors.
- Each elevator should have a capacity limit and should not exceed it.
- Users should be able to request an elevator from any floor and select a destination floor.
- The elevator system should efficiently handle user requests and optimize the movement of elevators to minimize waiting time.
- The system should prioritize requests based on the direction of travel and the proximity of the elevators to the requested floor.
- The elevators should be able to handle multiple requests concurrently and process them in an optimal order.
- The system should ensure thread safety and prevent race conditions when multiple threads interact with the elevators.

lifeCycle:
                HALL CALL  (User requesting for elevator from outside)
                    ↓
        requestElevator(5, UP)
                    ↓
            Elevator assigned
                    ↓
        Elevator moves to 5
                    ↓
            Passenger enters
                    ↓
                CAR CALL   (Inside Elevator user selecting the destination floor)
                    ↓
        selectDestination(10)
                    ↓
        Elevator moves to 10
                    ↓
        Passenger gets out

That is the cleanest mental model for the Elevator LLD.
*/
enum class Direction
{
    UP,
    DOWN,
    IDLE
};

// Elevator represents one car and owns all state required to move it:
// current floor, direction, passenger count, and pending stops.
class Elevator
{
private:
    int id;
    int currentFloor;
    int capacity;
    int passengers;

    Direction direction;

    set<int> upStops;
    set<int> downStops;

public:
    // Creates an idle elevator at startFloor with the given passenger limit.
    Elevator(int id, int capacity, int startFloor = 0)
        : id(id),
          currentFloor(startFloor),
          capacity(capacity),
          passengers(0),
          direction(Direction::IDLE)
    {
    }

    int getId() const
    {
        return id;
    }

    int getFloor() const
    {
        return currentFloor;
    }

    // Returns the current movement direction of the elevator.
    Direction getDirection() const
    {
        return direction;
    }

    bool isFull() const
    {
        return passengers >= capacity;
    }

    bool isIdle() const
    {
        return direction == Direction::IDLE;
    }

    // Adds a floor to the appropriate ordered stop set. The sets allow the
    // elevator to serve upward stops in ascending order and downward stops
    // in descending order, similar to the LOOK/SCAN scheduling approach.
    void addStop(int floor)
    {
        if (floor == currentFloor)
            return;

        if (floor > currentFloor)
            upStops.insert(floor);
        else
            downStops.insert(floor);

        if (direction == Direction::IDLE)
        {
            direction = (floor > currentFloor)
                            ? Direction::UP
                            : Direction::DOWN;
        }
    }

    // Boards one passenger and registers that passenger's destination.
    // Returns false when the elevator has reached its capacity.
    bool addPassenger(int destination)
    {
        if (isFull())
            return false;

        passengers++;
        addStop(destination);

        return true;
    }

    // Advances the elevator by one floor and removes a stop when it is
    // reached. This method is called once per simulation time step.
    void move()
    {
        if (direction == Direction::UP)
        {
            currentFloor++;

            if (upStops.count(currentFloor))
            {
                upStops.erase(currentFloor);
                passengers--;
            }

            if (upStops.empty())
            {
                if (!downStops.empty())
                    direction = Direction::DOWN;
                else
                    direction = Direction::IDLE;
            }
        }
        else if (direction == Direction::DOWN)
        {
            currentFloor--;

            if (downStops.count(currentFloor))
            {
                downStops.erase(currentFloor);
                passengers--;
            }

            if (downStops.empty())
            {
                if (!upStops.empty())
                    direction = Direction::UP;
                else
                    direction = Direction::IDLE;
            }
        }
    }

    // Calculates how suitable this elevator is for a hall call. A smaller
    // score means a shorter pickup distance. An elevator moving in another
    // direction, or one that has passed the requested floor, is rejected.
    int getScore(int floor, Direction requestedDirection) const
    {
        // An idle elevator can be sent directly to the requested floor.
        if (isIdle())
            return abs(currentFloor - floor);

        // A moving elevator is considered only when it is travelling toward
        // the caller and has not passed the caller's floor.
        if (direction == requestedDirection)
        {
            if (direction == Direction::UP &&
                floor >= currentFloor)
            {
                return floor - currentFloor;
            }

            if (direction == Direction::DOWN &&
                floor <= currentFloor)
            {
                return currentFloor - floor;
            }
        }

        return INT_MAX;
    }
};

// ElevatorSystem coordinates all elevator cars. It handles hall calls from
// building floors, car calls for destinations, elevator selection, and the
// simulation clock. Each Elevator remains responsible for its own movement.
class ElevatorSystem
{
private:
    vector<Elevator> elevators;

public:
    // Creates elevatorCount elevators, each with the same passenger capacity.
    ElevatorSystem(int elevatorCount, int capacity)
    {
        for (int i = 1; i <= elevatorCount; i++)
        {
            elevators.emplace_back(i, capacity);
        }
    }

    // Finds the closest elevator that is not full and is suitable for the
    // requested direction. Returns nullptr if no elevator can accept a call.
    Elevator *findBestElevator(int floor, Direction direction)
    {
        Elevator *best = nullptr;
        int bestScore = INT_MAX;

        for (auto &elevator : elevators)
        {
            if (elevator.isFull())
                continue;

            int score = elevator.getScore(floor, direction);

            if (score < bestScore)
            {
                bestScore = score;
                best = &elevator;
            }
        }

        return best;
    }

    // Handles a hall call. The selected elevator receives the pickup floor
    // as a stop and is returned so the caller can issue a car call afterward.
    Elevator *requestElevator(int floor, Direction direction)
    {
        Elevator *elevator = findBestElevator(floor, direction);

        if (elevator == nullptr)
        {
            cout << "No elevator available\n";
            return nullptr;
        }

        elevator->addStop(floor);

        cout << "Elevator "
             << elevator->getId()
             << " assigned\n";

        return elevator;
    }

    // Handles a car call from a passenger inside the selected elevator.
    // Passing nullptr is treated as an invalid request.
    bool selectDestination(Elevator *elevator, int destination)
    {
        if (elevator == nullptr)
            return false;

        return elevator->addPassenger(destination);
    }

    /*
        requestElevator(5, Direction::UP);
        means: "I'm at floor 5 and I want to travel upward."

        while: selectDestination(elevator, 10);
        means: "I'm inside this elevator and my destination is floor 10."

        So UP/DOWN is not the destination. It is the passenger's desired travel direction, which is particularly useful for selecting an elevator.
    */

    // Advances every elevator by one floor. Repeated calls simulate time
    // passing until all elevators finish their pending stops.
    void step()
    {
        for (auto &elevator : elevators)
        {
            elevator.move();
        }
    }
};
int main()
{
    // Flow: a passenger makes a hall call, the system assigns an elevator,
    // the passenger selects a destination, and repeated steps move the cars.
    ElevatorSystem system(2, 3);

    // Person at floor 3 wants to go UP
    Elevator *e1 = system.requestElevator(3, Direction::UP);

    if (e1)
        system.selectDestination(e1, 7);

    // Person at floor 1 wants to go UP
    Elevator *e2 = system.requestElevator(1, Direction::UP);

    if (e2)
        system.selectDestination(e2, 5);

    // Simulate elevator movement
    for (int i = 0; i < 10; i++)
    {
        system.step();
    }

    return 0;
}
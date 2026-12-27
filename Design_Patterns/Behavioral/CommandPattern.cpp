#include <bits/stdc++.h>
using namespace std;

/*
What is the Command Design Pattern?

The Command Design Pattern is a behavioral design pattern that encapsulates a request as an object.

In simple words:
Instead of directly calling an operation on an object, we wrap that operation inside a separate Command object.

This allows us to:

Execute operations without knowing their implementation.
Queue operations for later execution.
Implement Undo/Redo functionality.
Log or track operations.
Decouple the object requesting an operation from the object performing it.

Problem Without Command Pattern

Consider a smart home application.

You have a remote control that operates lights and fans.

class RemoteControl {
public:
    void pressButton(string device) {
        if (device == "light") {
            cout << "Turning ON light\n";
        }
        else if (device == "fan") {
            cout << "Turning ON fan\n";
        }
    }
};
Problems

1. Tight coupling

The remote control knows which devices exist and how to operate them.

2. Violates Open/Closed Principle

Whenever a new device is added, we must modify RemoteControl.

3. Difficult to implement Undo/Redo

The remote doesn't store operations as independent objects.

4. Difficult to queue operations

Operations are directly executed rather than represented as objects.

Solution: Encapsulate each operation inside a separate Command class.
*/

class Light
{
public:
    void turnOn()
    {
        cout << "Lights turn on\n";
    }
    void turnOff()
    {
        cout << "Lights turn off\n";
    }
};

// Interface
class Command
{
public:
    virtual void execute() = 0;
    virtual void undo() = 0; // optional in command pattern
    virtual ~Command() = default;
};

class TurnOnCommand : public Command
{
    Light &light;
    bool executed = false;

public:
    TurnOnCommand(Light &light) : light(light) {}
    void execute() override
    {
        executed = true;
        light.turnOn();
    }

    void undo() override
    {
        if (executed)
        {
            executed = false;
            light.turnOff();
        }
    }
};
class TurnOffCommand : public Command
{
    Light &light;
    bool executed = false;

public:
    TurnOffCommand(Light &light) : light(light) {}
    void execute() override
    {
        executed = true;
        light.turnOff();
    }

    void undo() override
    {
        if (executed)
        {
            executed = false;
            light.turnOn();
        }
    }
};

// Invoker
/*The remote doesn't know whether the command operates a light, fan, television, or another device.
It only knows the Command interface.*/

class RemoteControl
{
private:
    Command *m_cmd;

public:
    void setCommand(Command *cmd) { m_cmd = cmd; }
    void pressButton()
    {
        if (m_cmd)
        {
            m_cmd->execute();
        }
    }
    void pressUndo()
    {
        if (m_cmd)
        {
            m_cmd->undo();
        }
    }
};
int main()
{
    Light light;
    RemoteControl remote;
    TurnOnCommand onCommand(light);
    TurnOffCommand offCommand(light);

    remote.setCommand(&onCommand);
    remote.pressButton();
    remote.pressUndo();

    remote.setCommand(&offCommand);
    remote.pressButton();
    remote.pressUndo();

    return 0;
}
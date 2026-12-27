#include <bits/stdc++.h>
using namespace std;

/*
Define the skeleton of an algorithm in a base class.
Allow subclasses to redefine some steps of the algorithm without changing its structure.
*/

class MusicPlayer
{
public:
    // Template method fixed skeleton
    void playSong()
    {
        openFile();

        play(); // virtul method allow subclasse to define it..
    }

    void openFile()
    {
        cout << "Opening the file explore\n";
    }

    virtual void play() = 0;
};

class Mp4Player : public MusicPlayer
{
public:
    void play() override
    {
        cout << "Playing MP4 Song\n";
    }
};

class Mp3Player : public MusicPlayer
{
public:
    void play() override
    {
        cout << "Playing MP3 Song\n";
    }
};

// Example2:

/*
    Without Template Method
    class CSVProcessor {
public:
    void process() {
        openFile();
        parseCSV();
        validateCSV();
        processData();
        closeFile();
    }
};

class JSONProcessor {
public:
    void process() {
        openFile();
        parseJSON();
        validateJSON();
        processData();
        closeFile();
    }
};

    Problems
        • Duplicate workflow logic.
        • Each class independently controls the execution sequence.
        • Changing the common workflow requires modifying multiple classes.
        • A developer might accidentally forget a required step.
    Solution: Move the common workflow into a base class.

*/

// Abstract Base Class
class DataProcessor
{
public:
    // Template Method
    void process()
    {
        openFile();
        parseData();
        validateData();
        processData();
        closeFile();
    }

    virtual ~DataProcessor() = default;

protected:
    // Steps that vary derived class must implements on there own logic
    virtual void parseData() = 0;
    virtual void validateData() = 0;
    
    // Common operations
    void openFile() { cout << "Opening file\n"; }
    void processData() { cout << "Processing data\n"; }
    void closeFile() { cout << "Closing file\n"; }
};

// Concrete Class 1
class CSVProcessor : public DataProcessor
{
protected:
    void parseData() override
    {
        cout << "Parsing CSV data\n";
    }

    void validateData() override
    {
        cout << "Validating CSV data\n";
    }
};

// Concrete Class 2
class JSONProcessor : public DataProcessor
{
protected:
    void parseData() override
    {
        cout << "Parsing JSON data\n";
    }

    void validateData() override
    {
        cout << "Validating JSON data\n";
    }
};

void example2()
{

    CSVProcessor csv;
    JSONProcessor json;

    cout << "CSV Processing:\n";
    csv.process();

    cout << "\nJSON Processing:\n";
    json.process();
}

int main()
{
    MusicPlayer *ptrMp3 = new Mp3Player();
    ptrMp3->playSong();

    MusicPlayer *ptrMp4 = new Mp4Player();
    ptrMp4->playSong();

    delete ptrMp3;
    delete ptrMp4;

    ptrMp3 = nullptr;
    ptrMp4 = nullptr;

    example2();

    return 0;
}
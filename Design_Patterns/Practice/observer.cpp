#include <iostream>
#include <unordered_set>
#include <vector>

using namespace std;
// observer
class WeatherObserver;

// subject
class WeatherStation
{

private:
    float temprature{0};
    float humidity{0};
    float windSpeed{0};
    unordered_set<WeatherObserver *> m_observers;
    void notify();

public:
    void setMeasurements(float temp, float humidity, float windspeed)
    {
        this->temprature = temp;
        this->humidity = humidity;
        this->windSpeed = windspeed;
        // whenever the weather station data is updated, then notify to all register obsrevers..
        notify();
    }
    void addObserver(WeatherObserver *observer)
    {
        m_observers.insert(observer);
    }

    void removeObserver(WeatherObserver *observer)
    {
        m_observers.erase(observer);
    }

    float getTemprature() const { return temprature; }
    float getHumidity() const { return humidity; }
    float getWindSpeed() const { return windSpeed; }
};

class WeatherObserver
{
public:
    virtual void update(WeatherStation *weather) = 0;
    virtual ~WeatherObserver() = default;
};

void WeatherStation::notify()
{
    for (auto observer : m_observers)
    {
        observer->update(this);
    }
}

class WeatherCondition : public WeatherObserver
{
public:
    void update(WeatherStation *weather) override
    {
        if (!weather)
            throw invalid_argument("Invalid weather data");

        cout << "Current weather condition :" << endl;
        cout << "Temprature: " << weather->getTemprature()<<endl;
        cout << "Humidity: " << weather->getHumidity()<<endl;
        cout << "Windspeed: " << weather->getWindSpeed()<<endl;
    }
};

// It shows avg of temprature
class WeatherStatistics : public WeatherObserver
{
private:
    float sumTemprature{0};
    int readingCnt{0};

public:
    void update(WeatherStation *weather) override
    {
        if (!weather)
            throw invalid_argument("Invalid weather data");

        sumTemprature += weather->getTemprature();
        readingCnt++;

        float avg = sumTemprature / readingCnt;
        cout << "Avg. temprature: " << avg << endl;
    }
};

int main()
{

    WeatherStation station;
    WeatherStatistics stat;
    WeatherCondition condition;

    station.addObserver(&condition);
    station.addObserver(&stat);

    station.setMeasurements(18.2, 98, 60);
    station.removeObserver(&stat);

    station.setMeasurements(20.2, 68, 50);

    return 0;
}
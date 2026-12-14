#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <memory>

// Observer Interface
class Observer {
public:
    virtual ~Observer() = default;
    virtual void update(float temperature) = 0;
};

// Subject Interface
class Subject {
public:
    virtual ~Subject() = default;
    virtual void attach(std::shared_ptr<Observer> observer) = 0;
    virtual void detach(std::shared_ptr<Observer> observer) = 0;
    virtual void notify() = 0;
};

// Concrete Subject
class WeatherStation : public Subject {
private:
    std::vector<std::weak_ptr<Observer>> observers; // weak_ptr prevents dangling pointers & memory leaks
    float temperature = 0.0f;

public:
    void attach(std::shared_ptr<Observer> observer) override {
        observers.push_back(observer);
    }

    void detach(std::shared_ptr<Observer> observer) override {
        observers.erase(
            std::remove_if(observers.begin(), observers.end(),
                [&](const std::weak_ptr<Observer>& wp) {
                    auto sp = wp.lock();
                    return !sp || sp == observer;
                }),
            observers.end()
        );
    }

    void notify() override {
        auto it = observers.begin();
        while (it != observers.end()) {
            if (auto obs = it->lock()) {
                obs->update(temperature);
                ++it;
            } else {
                // Automatically clean up expired observers
                it = observers.erase(it);
            }
        }
    }

    void setTemperature(float newTemp) {
        std::cout << "\n[WeatherStation] Temperature updated to " << newTemp << "°C\n";
        temperature = newTemp;
        notify();
    }
};

// Concrete Observers
class PhoneDisplay : public Observer {
private:
    std::string owner;

public:
    explicit PhoneDisplay(std::string ownerName) : owner(std::move(ownerName)) {}

    void update(float temperature) override {
        std::cout << "  -> [" << owner << "'s Phone] Notification: Current temp is " 
                  << temperature << "°C\n";
    }
};

class SmartThermostat : public Observer {
public:
    void update(float temperature) override {
        if (temperature < 18.0f) {
            std::cout << "  -> [SmartThermostat] Temp is " << temperature 
                      << "°C. Turning heating ON.\n";
        } else {
            std::cout << "  -> [SmartThermostat] Temp is " << temperature 
                      << "°C. Heating remains OFF.\n";
        }
    }
};

// Client Code
int main() {
    WeatherStation station;

    auto alexPhone = std::make_shared<PhoneDisplay>("Alex");
    auto thermostat = std::make_shared<SmartThermostat>();

    station.attach(alexPhone);
    station.attach(thermostat);

    station.setTemperature(22.5f);
    station.setTemperature(16.0f);

    // Detach Alex's phone; only the thermostat receives the next update
    station.detach(alexPhone);
    station.setTemperature(19.0f);

    return 0;
}

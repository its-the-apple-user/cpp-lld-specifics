#include <iostream>
#include <string>
#include <vector>
#include <memory> // For std::unique_ptr

// Abstract Interface (pure abstract class - all methods are pure virtual)
// Represents an abstraction for any device that can be powered on/off and has status.
class IPowerableDevice {
public:
    virtual void powerOn() = 0;
    virtual void powerOff() = 0;
    virtual bool isPoweredOn() const = 0;
    virtual std::string getDeviceType() const = 0;
    virtual ~IPowerableDevice() = default; // Important for interfaces too
};

// Concrete implementation 1
class Television : public IPowerableDevice {
private:
    bool poweredOn;
    std::string brand;
public:
    Television(const std::string& b) : brand(b), poweredOn(false) {}
    void powerOn() override {
        poweredOn = true;
        std::cout << brand << " Television is now ON." << std::endl;
    }
    void powerOff() override {
        poweredOn = false;
        std::cout << brand << " Television is now OFF." << std::endl;
    }
    bool isPoweredOn() const override {
        return poweredOn;
    }
    std::string getDeviceType() const override {
        return "Television";
    }
    void changeChannel(int channel) { // Specific method, not part of the abstraction
        if (poweredOn) {
            std::cout << brand << " Television changing to channel " << channel << std::endl;
        } else {
            std::cout << brand << " Television is off, cannot change channel." << std::endl;
        }
    }
};

// Concrete implementation 2
class SmartSpeaker : public IPowerableDevice {
private:
    bool poweredOn;
    std::string name;
public:
    SmartSpeaker(const std::string& n) : name(n), poweredOn(false) {}
    void powerOn() override {
        poweredOn = true;
        std::cout << name << " Smart Speaker is now ON. Ready for commands." << std::endl;
    }
    void powerOff() override {
        poweredOn = false;
        std::cout << name << " Smart Speaker is now OFF. Goodbye!" << std::endl;
    }
    bool isPoweredOn() const override {
        return poweredOn;
    }
    std::string getDeviceType() const override {
        return "Smart Speaker";
    }
    void playMusic(const std::string& song) { // Specific method
        if (poweredOn) {
            std::cout << name << " Smart Speaker playing: " << song << std::endl;
        } else {
            std::cout << name << " Smart Speaker is off." << std::endl;
        }
    }
};

// A function that operates on the abstraction
void manageDevice(IPowerableDevice& device) {
    std::cout << "\n--- Managing " << device.getDeviceType() << " ---" << std::endl;
    if (!device.isPoweredOn()) {
        device.powerOn();
    }
    std::cout << "Device is powered on: " << (device.isPoweredOn() ? "Yes" : "No") << std::endl;
    device.powerOff();
    std::cout << "Device is powered on: " << (device.isPoweredOn() ? "Yes" : "No") << std::endl;
}

int main() {
    Television tv("Samsung");
    SmartSpeaker speaker("Echo Dot");

    manageDevice(tv);
    manageDevice(speaker);

    // You can call specific methods if you know the concrete type
    tv.changeChannel(5);
    speaker.playMusic("Bohemian Rhapsody");

    // Using a collection of abstract types
    std::vector<std::unique_ptr<IPowerableDevice>> devices;
    devices.push_back(std::make_unique<Television>("LG"));
    devices.push_back(std::make_unique<SmartSpeaker>("Google Home"));

    std::cout << "\n--- Iterating through devices ---" << std::endl;
    for (const auto& dev : devices) {
        std::cout << "Device Type: " << dev->getDeviceType() << ", Powered On: " << (dev->isPoweredOn() ? "Yes" : "No") << std::endl;
        dev->powerOn();
    }

    return 0;
}

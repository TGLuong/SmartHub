#include "core/NetworkManager.hpp"
#include "core/EventLoop.hpp"
#include "platform/SimulatedTempSensor.hpp"
#include "platform/VirtualSwitch.hpp"
#include <iostream>

int main() {
    std::cout << "Starting SmartHub Application..." << std::endl;

    SmartHub::Core::EventLoop eventLoop;
    eventLoop.start();

    // SmartHub::Platform::SimulatedTempSensor tempSensor(eventLoop);
    // tempSensor.start();

    SmartHub::Platform::VirtualSwitch virtualSwitch;

    SmartHub::Core::NetworkManager networkManager(eventLoop, virtualSwitch);
    networkManager.start();

    std::cout << "Press Enter to stop the application..." << std::endl;
    std::cin.get();

    std::cout << "Stopping SmartHub Application..." << std::endl;
    // tempSensor.stop();
    eventLoop.stop();
    std::cout << "SmartHub Application stopped." << std::endl;
    return 0;
}
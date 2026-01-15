#include "platform/SimulatedTempSensor.hpp"
#include <iostream>
#include <chrono>

#include <random>

namespace SmartHub::Platform {
    SimulatedTempSensor::SimulatedTempSensor(Core::EventLoop& eventLoop) : m_eventLoop(eventLoop), m_running(false) {}

    SimulatedTempSensor::~SimulatedTempSensor() {
        stop();
    }

    void SimulatedTempSensor::start() {
        if (m_running) return;

        m_running = true;
        m_sensingThread = std::thread(&SimulatedTempSensor::poll, this);
    }

    void SimulatedTempSensor::stop() {
        if (!m_running) return;

        m_running = false;
        if (m_sensingThread.joinable()) {
            m_sensingThread.join();
        }
    }

    void SimulatedTempSensor::poll() {
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_real_distribution<float> dist(20.0, 35.0);

        while (m_running) {
            std::this_thread::sleep_for(std::chrono::seconds(1));
            if (!m_running) break;

            float currentTemp = dist(gen);

            m_eventLoop.post([currentTemp] {
                std::cout << "Current temperature: " << currentTemp << "°C" << std::endl;
                if (currentTemp > 30.0) {
                    std::cout << "Warning: High temperature detected!" << std::endl;
                }
            });
        }
    }
} // namespace Smarthub::Platform
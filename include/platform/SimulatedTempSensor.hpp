#pragma once

#include "core/EventLoop.hpp"
#include <thread>
#include <atomic>

namespace SmartHub::Platform {
    class SimulatedTempSensor {
    public:
        explicit SimulatedTempSensor(Core::EventLoop& eventLoop);

        ~SimulatedTempSensor();

        SimulatedTempSensor(const SimulatedTempSensor&) = delete;
        SimulatedTempSensor& operator=(const SimulatedTempSensor&) = delete;

        void start();
        void stop();

    private:
        void poll();

        Core::EventLoop& m_eventLoop;
        std::thread m_sensingThread;
        std::atomic<bool> m_running;
    };
} // namespace Smarthub::Platform
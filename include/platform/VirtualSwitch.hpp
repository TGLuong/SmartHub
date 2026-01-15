#pragma once
#include <mutex>
#include <functional>
#include <vector>
#include <string>

namespace SmartHub::Platform {
    class VirtualSwitch {
    public:
        using StateCallback = std::function<void(bool)>;

        VirtualSwitch() : m_isOn(false) {}

        void setState(bool on) {
            std::lock_guard<std::mutex> lock(m_mutex);
            if (m_isOn != on) {
                m_isOn = on;
                notifyObservers(m_isOn);
            }
        }

        bool getState() const {
            std::lock_guard<std::mutex> lock(m_mutex);
            return m_isOn;
        }

        void onStateChange(StateCallback callback) {
            std::lock_guard<std::mutex> lock(m_mutex);
            m_observers.push_back(std::move(callback));
        }
    private:
        void notifyObservers(bool state) {
            for (const auto& observer : m_observers) {
                observer(state);
            }
        }

        mutable std::mutex m_mutex;
        bool m_isOn;
        std::vector<StateCallback> m_observers;

    };

} // namespace SmartHub::Platform
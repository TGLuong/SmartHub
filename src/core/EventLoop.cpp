#include "core/EventLoop.hpp"
#include <iostream>

namespace SmartHub::Core {
    EventLoop::EventLoop() : m_running(false), m_stopRequested(false) {}

    EventLoop::~EventLoop() {
        stop();
    }

    void EventLoop::start() {
        if (m_running) return;

        m_running = true;
        m_stopRequested = false;

        m_workerThread = std::thread(&EventLoop::run, this);
    }

    void EventLoop::stop() {
        if (!m_running) return;

        {
            std::lock_guard<std::mutex> lock(m_queueMutex);
            m_stopRequested = true;
        }

        m_cv.notify_one();

        if (m_workerThread.joinable()) {
            m_workerThread.join();
        }
        m_running = false;
    }

    void EventLoop::post(Task task) {
        {
            std::lock_guard<std::mutex> lock(m_queueMutex);
            m_taskQueue.push(std::move(task));
        }

        m_cv.notify_one();
    }

    void EventLoop::run() {
        while (true) {
            Task currentTask;
            {
                std::unique_lock<std::mutex> lock(m_queueMutex);
                m_cv.wait(lock, [this]() { return !m_taskQueue.empty() || m_stopRequested; });
                if (m_stopRequested && m_taskQueue.empty()) {
                    return;
                }

                currentTask = std::move(m_taskQueue.front());
                m_taskQueue.pop();
            }

            if (currentTask) {
                currentTask();
            }
        }
    }
} // namespace SmartHub::Core
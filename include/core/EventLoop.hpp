#pragma once

#include <queue>
#include <mutex>
#include <thread>
#include <functional>
#include <condition_variable>
#include <atomic>

namespace SmartHub::Core {
    class EventLoop {
    public:
        using Task = std::function<void()>;

        EventLoop();
        ~EventLoop();

        EventLoop(const EventLoop&) = delete;
        EventLoop& operator=(const EventLoop&) = delete;

        void post(Task task);
        void start();
        void stop();
    private:
        void run();

        std::queue<Task> m_taskQueue;
        std::mutex m_queueMutex;
        std::condition_variable m_cv;

        std::thread m_workerThread;
        std::atomic<bool> m_running;
        std::atomic<bool> m_stopRequested;
    };
} // namespace SmartHub::Core
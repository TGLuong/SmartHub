#pragma once

#include "core/EventLoop.hpp"
#include "platform/VirtualSwitch.hpp"
#include <iostream>
#include <string>
#include <set>
#include <boost/beast/core.hpp>
#include <boost/beast/websocket.hpp>
#include <boost/asio/ip/tcp.hpp>
#include <boost/asio/dispatch.hpp>

namespace SmartHub::Core {
    class WebSocketSession;

    class NetworkManager {
    public:
        NetworkManager(EventLoop& eventLoop, Platform::VirtualSwitch& sw);
        ~NetworkManager();

        void start();
        void stop();

        void registerSession(std::shared_ptr<WebSocketSession> session);
        void unregisterSession(WebSocketSession* session);

    private:
        void listenForConnections();
        void broadcastState(bool isOn);

        EventLoop& m_loop;
        Platform::VirtualSwitch& m_switch;

        boost::asio::io_context m_ioc;
        boost::asio::ip::tcp::acceptor m_acceptor;
        std::thread m_serverThread;

        std::mutex m_sessionMutex;
        std::set<WebSocketSession*> m_sessions;
    };

} // namespace SmartHub::Core
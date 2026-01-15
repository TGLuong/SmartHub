#include "core/NetworkManager.hpp"
#include <iostream>

using tcp = boost::asio::ip::tcp;

namespace SmartHub::Core {
    class WebSocketSession: public std::enable_shared_from_this<WebSocketSession> {
    public:
        WebSocketSession(tcp::socket socket, NetworkManager& manager) : m_ws(std::move(socket)), m_manager(manager) {}

        void start() {
            m_ws.async_accept([self = shared_from_this()](boost::beast::error_code ec) {
                if (ec) { std::cerr << "WebSocket accept error: " << ec.message() << std::endl; return; }

                self->m_manager.registerSession(self);
            });
        }

        void send(const std::string& message) {
            auto self = shared_from_this();
            boost::asio::post(m_ws.get_executor(), [self, message]() {
                self->m_ws.text(true);
                self->m_ws.write(boost::asio::buffer(message));
            });
        }

        void doRead() {
            m_ws.async_read(m_buffer, [self = shared_from_this()](boost::beast::error_code ec, std::size_t bytes) {
                if (ec == boost::beast::websocket::error::closed) {
                    self->m_manager.unregisterSession(self.get());
                    return;
                }

                if (ec) {
                    std::cout << "WebSocket read error: " << ec.message() << std::endl;
                    self->m_manager.unregisterSession(self.get());
                    return;
                }

                std::string data = boost::beast::buffers_to_string(self->m_buffer.data());
                std::cout << "Received message: " << data << std::endl;
                self->m_buffer.consume(bytes);
                self->doRead();
            });
        }

    private:
        boost::beast::websocket::stream<tcp::socket> m_ws;
        boost::beast::flat_buffer m_buffer;
        NetworkManager& m_manager;
    };

    NetworkManager::NetworkManager(Core::EventLoop& eventLoop, Platform::VirtualSwitch& sw) 
        : m_loop(eventLoop), m_switch(sw) , m_acceptor(m_ioc, {tcp::v4(), 8080})
    {
        m_switch.onStateChange([this](bool isOn) { this->broadcastState(isOn); });
    }

    NetworkManager::~NetworkManager() {
        stop();
    }

    void NetworkManager::start() {
        std::cout << "[NetworkManager] Boost.Beast listening on port 8080" << std::endl;
        listenForConnections();
        m_serverThread = std::thread([this]() {
            m_ioc.run();
        });
    }

    void NetworkManager::stop() {
        m_ioc.stop();
        if (m_serverThread.joinable()) {
            m_serverThread.join();
        }
    }

    void NetworkManager::listenForConnections() {
        std::cout << "[NetworkManager] Listening for connections..." << std::endl;
        m_acceptor.async_accept([this](boost::beast::error_code ec, tcp::socket socket) {
            if (!ec) {
                std::make_shared<WebSocketSession>(std::move(socket), *this)->start();
            }
            listenForConnections();
        });
    }

    void NetworkManager::registerSession(std::shared_ptr<WebSocketSession> session) {
        std::lock_guard<std::mutex> lock(m_sessionMutex);
        m_sessions.insert(session.get());
        std::cout << "[NetworkManager] New WebSocket session registered. Total sessions: " << m_sessions.size() << std::endl;
    }

    void NetworkManager::unregisterSession(WebSocketSession* session) {
        std::lock_guard<std::mutex> lock(m_sessionMutex);
        m_sessions.erase(session);
        std::cout << "[NetworkManager] WebSocket session unregistered. Total sessions: " << m_sessions.size() << std::endl;
    }

    void NetworkManager::broadcastState(bool isOn) {
        std::string payload = isOn ? R"({"event": "SWITCH_ON"})" : R"({"event": "SWITCH_OFF"})";

        boost::asio::post(m_ioc, [this, payload]() {
            std::lock_guard<std::mutex> lock(m_sessionMutex);

            for (auto* session : m_sessions) {
                session->send(payload);
            }
        });
    }
} // namespace SmartHub::Core
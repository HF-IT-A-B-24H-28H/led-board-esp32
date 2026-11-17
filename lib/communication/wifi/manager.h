#pragma once

#include <WiFi.h>
#include <fsm.h>
#include <timeout.h>

namespace wifi
{

class Manager
{
  public:
    Manager();
    virtual ~Manager() = default;

    void reset();
    bool run();
    bool connect(const char *ssid, const char *psk);
    bool connected();
    void disconnect(void);
    bool disconnected();
    IPAddress getIp();
    const uint8_t *getMac();

  private:
    enum State : fsm::FSM::StateId
    {
        Disconnected = 0,
        Connecting,
        Connected,
        Disconnecting,
        Count, // Sentinel
    };

    static bool disconnected(fsm::FSM &fsm, fsm::FSM::Reason reason, void *context);
    static bool connecting(fsm::FSM &fsm, fsm::FSM::Reason reason, void *context);
    static bool connected(fsm::FSM &fsm, fsm::FSM::Reason reason, void *context);
    static bool disconnecting(fsm::FSM &fsm, fsm::FSM::Reason reason, void *context);

    static const fsm::FSM::State states[static_cast<size_t>(State::Count)];
    WiFiClass &wifi_ = WiFi;
    static constexpr uint32_t connectionTimeout_ms = 500;
    helper::Timeout timeout_ = helper::Timeout(connectionTimeout_ms);
    fsm::FSM fsm_;
    const char *ssid_;
    const char *psk_;
    static constexpr uint32_t macLength = 6;
    uint8_t mac_[macLength];
};

} // namespace wifi
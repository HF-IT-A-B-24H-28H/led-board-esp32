#pragma once

#include <PubSubClient.h>
#include <WiFi.h>
#include <fsm.h>
#include <string>
#include <timeout.h>
#include <unordered_map>

namespace mqtt
{

using MessageHandler = void (*)(void *context, const char *topic, const void *data, size_t len);

struct MessageHandlerRegistration
{
    MessageHandler handler;
    void *context;
};

class Client
{
  public:
    Client();
    virtual ~Client();

    void reset();
    bool run();
    void setCredentials(const char *user, const char *password);
    bool connect(const char *clientId, const char *broker, int port);
    bool isConnected();
    void disconnect();
    bool publish(const char *topic, const void *data, size_t len, bool retain = false);
    bool publish(const char *topic, const char *str, bool retain = false);
    bool subscribe(const char *topic, MessageHandler handler, void *context);
    bool unsubscribe(const char *topic, MessageHandler handler, void *context);

  protected:
    virtual void onTopicReceived(const char *topic, const void *data, size_t length);

  private:
    fsm::FSM fsm_;
    WiFiClient wifi_client_;
    PubSubClient client_ = wifi_client_;
    const char *client_id_;
    const char *user_;
    const char *password_;
    const char *broker_ip_;
    std::unordered_map<std::string, MessageHandlerRegistration> topics_;

    enum State : fsm::FSM::StateId
    {
        Disconnected = 0,
        Connecting,
        Connected,
        Disconnecting,
        ReconnectTimeout,
        Count, // Sentinel
    };

    static bool disconnected(fsm::FSM &fsm, fsm::FSM::Reason reason, void *context);
    static bool connecting(fsm::FSM &fsm, fsm::FSM::Reason reason, void *context);
    static bool connected(fsm::FSM &fsm, fsm::FSM::Reason reason, void *context);
    static bool disconnecting(fsm::FSM &fsm, fsm::FSM::Reason reason, void *context);
    static bool reconnectTimeout(fsm::FSM &fsm, fsm::FSM::Reason reason, void *context);

    static const fsm::FSM::State states_[static_cast<size_t>(State::Count)];

    static constexpr uint32_t connectionTimeout_ms = 1000;
    helper::Timeout timeout_ = helper::Timeout(connectionTimeout_ms);
};

} // namespace mqtt
#include "client.h"
#include <Arduino.h>
#include <cstring>
#include <fsm.h>

using namespace fsm;

namespace mqtt
{

static constexpr uint32_t reconnect_delay_ms = 5000;

const FSM::State Client::states_[static_cast<size_t>(Client::State::Count)] = {
    {"Disconnected", &Client::disconnected},
    {"Connecting", &Client::connecting},
    {"Connected", &Client::connected},
    {"Disconnecting", &Client::disconnecting},
    {"Reconnect Timeout", &Client::reconnectTimeout},
};

Client::Client()
    : fsm_(states_, static_cast<size_t>(State::Count), static_cast<size_t>(State::Disconnected), this, "MQTT")
{
    client_.setCallback(
        [this](char *top, byte *pay, unsigned int len) { onTopicReceived(top, pay, static_cast<size_t>(len)); });
}

Client::~Client()
{
    reset();
}

bool Client::connect(const char *client_id, const char *broker, int port)
{
    if (client_id == nullptr || broker == nullptr || isConnected())
    {
        return false;
    }

    client_id_ = client_id;
    broker_ip_ = broker;
    client_.setServer(broker_ip_, port);

    fsm_.transitionTo(State::Connecting);

    return true;
}

bool Client::isConnected()
{
    return client_.connected();
}

void Client::disconnect()
{
    if (client_.connected())
    {
        fsm_.transitionTo(State::Disconnecting);
    }

    client_id_ = "";
}

bool Client::run()
{
    return fsm_.run();
}

void Client::reset()
{
    if (!isConnected())
    {
        return;
    }

    fsm_.transitionTo(State::Disconnecting);

    while (isConnected())
    {
        run();
    }
}

void Client::setCredentials(const char *user, const char *password)
{
    user_ = user ? user : "";
    password_ = password ? password : "";
}

bool Client::publish(const char *topic, const void *data, size_t length, bool retain)
{
    if (topic == nullptr || data == nullptr)
    {
        return false;
    }

    return client_.publish(topic, (const uint8_t *)data, length, retain);
}

bool Client::publish(const char *topic, const char *str, bool retain)
{
    if (topic == nullptr || str == nullptr)
    {
        return false;
    }

    return client_.publish(topic, (const uint8_t *)str, strlen(str), retain);
}

bool Client::subscribe(const char *topic, MessageHandler handler, void *context)
{
    if (topic == nullptr || handler == nullptr)
    {
        return false;
    }

    topics_[std::string(topic)] = {handler, context};

    if (client_.connected())
    {
        client_.subscribe(topic);
    }

    return true;
}

bool Client::unsubscribe(const char *topic, MessageHandler handler, void *context)
{
    if (topic == nullptr)
    {
        return false;
    }

    client_.unsubscribe(topic);
    topics_.erase(std::string(topic));
    return true;
}

void Client::onTopicReceived(const char *topic, const void *data, size_t length)
{
    if (topic == nullptr || data == nullptr)
    {
        return;
    }

    auto it = topics_.find(std::string(topic));
    if (it != topics_.end())
    {
        it->second.handler(it->second.context, topic, data, length);
    }
}

bool Client::disconnected([[maybe_unused]] FSM &fsm, [[maybe_unused]] FSM::Reason reason,
                          [[maybe_unused]] void *context)
{
    return true;
}

bool Client::connecting(FSM &fsm, FSM::Reason reason, void *context)
{
    Client *me = (Client *)context;

    switch (reason)
    {
    case FSM::Reason::Enter:
        if (strlen(me->user_) > 0 || strlen(me->password_) > 0)
        {
            me->client_.connect(me->client_id_, me->user_, me->password_);
        }
        else
        {
            me->client_.connect(me->client_id_);
        }

        me->timeout_.start();
        break;

    case FSM::Reason::Do: {
        int state = me->client_.state();
        switch (state)
        {
        default: {
            Serial.print("Connect error, state=");
            Serial.println(state);
            fsm.transitionTo(State::ReconnectTimeout);
            break;
        }

        case MQTT_DISCONNECTED: {
            // Wait
            break;
        }

        case MQTT_CONNECTED: {
            // Re-subscribe all topics after reconnect
            for (const auto &topic : me->topics_)
            {
                me->client_.subscribe(topic.first.c_str());
            }

            fsm.transitionTo(State::Connected);
            break;
        }
        }

        if (me->timeout_.has_timed_out())
        {
            Serial.println("Connection attempt timed out");
            me->client_.disconnect();
            fsm.transitionTo(State::ReconnectTimeout);
        }
    }
    break;

    default:
        break;
    }

    return true;
}

bool Client::connected(FSM &fsm, FSM::Reason reason, void *context)
{
    Client *me = (Client *)context;

    switch (reason)
    {
    case FSM::Reason::Do:
        if (!me->client_.connected())
        {
            fsm.transitionTo(State::ReconnectTimeout);
        }
        else
        {
            me->client_.loop();
        }
        break;

    default:
        break;
    }

    return true;
}

bool Client::disconnecting(FSM &fsm, FSM::Reason reason, void *context)
{
    Client *me = (Client *)context;

    switch (reason)
    {
    case FSM::Reason::Enter:
        me->client_.disconnect();
        break;

    case FSM::Reason::Do:
        if (!me->client_.connected())
        {
            fsm.transitionTo(State::Disconnected);
        }
        break;

    default:
        break;
    }

    return true;
}

bool Client::reconnectTimeout(FSM &fsm, FSM::Reason reason, void *context)
{
    Client *me = (Client *)context;

    switch (reason)
    {
    case FSM::Reason::Enter:
        me->timeout_.start(reconnect_delay_ms);
        Serial.print("Reconnect in ");
        Serial.print(reconnect_delay_ms);
        Serial.println("ms");
        break;

    case FSM::Reason::Do:
        if (me->timeout_.has_timed_out())
        {
            fsm.transitionTo(State::Connecting);
        }
        break;

    default:
        break;
    }

    return true;
}

} // namespace mqtt

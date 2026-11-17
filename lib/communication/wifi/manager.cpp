#include "manager.h"
#include <byte_to_hex.h>

using namespace fsm;

namespace wifi
{

const FSM::State Manager::states[static_cast<size_t>(State::Count)] = {
    {"Disconnected", &disconnected},
    {"Connecting", &connecting},
    {"Connected", &connected},
    {"Disconnecting", &disconnecting},
};

Manager::Manager()
    : fsm_(states, static_cast<size_t>(State::Count), static_cast<size_t>(State::Disconnected), this, "WiFi")
{
    wifi_.macAddress(mac_);
}

void Manager::reset()
{
    while (!disconnected())
    {
        run();
    }
}

bool Manager::run()
{
    return fsm_.run();
}

bool Manager::connect(const char *ssid, const char *psk)
{
    if (fsm_.getCurrentStateName() == "Disconnected")
    {
        ssid_ = ssid;
        psk_ = psk;

        fsm_.transitionTo(State::Connecting);
        return true;
    }

    return false;
}

bool Manager::connected()
{
    return fsm_.getCurrentStateName() == "Connected";
}

void Manager::disconnect()
{
    auto state_name = fsm_.getCurrentStateName();
    if ((state_name == "Connecting") || (state_name == "Connected"))
    {
        fsm_.transitionTo(State::Disconnecting);
    }
}

bool Manager::disconnected()
{
    return fsm_.getCurrentStateName() == "Disconnected";
}

IPAddress Manager::getIp()
{
    return wifi_.localIP();
}

const uint8_t *Manager::getMac()
{
    return mac_;
}

bool Manager::disconnected([[maybe_unused]] FSM &fsm, FSM::Reason reason, [[maybe_unused]] void *context)
{
    auto *me = (Manager *)context;

    switch (reason)
    {
    case FSM::Reason::Enter:
        Serial.println("WiFi disconnected.");
        break;
    }

    return true;
}

bool Manager::connecting(FSM &fsm, FSM::Reason reason, void *context)
{
    auto *me = (Manager *)context;

    switch (reason)
    {
    case FSM::Reason::Enter:
        Serial.print("Connecting to '");
        Serial.print(me->ssid_);
        Serial.print("'...");
        me->wifi_.begin(me->ssid_, me->psk_);
        me->timeout_.start();
        break;

    case FSM::Reason::Do:
        if (me->timeout_.has_timed_out())
        {
            Serial.print(".");
            me->timeout_.start();
        }

        if (me->wifi_.isConnected())
        {
            Serial.println("done");
            fsm.transitionTo(State::Connected);
        }
        break;
    }

    return true;
}

bool Manager::connected([[maybe_unused]] FSM &fsm, FSM::Reason reason, void *context)
{
    Manager *me = (Manager *)context;

    switch (reason)
    {
    case FSM::Reason::Enter: {
        Serial.println("WiFi connected");
        Serial.print("\tIP address: ");
        Serial.println(me->wifi_.localIP());
        char buffer[3];
        Serial.print("\tMAC address: ");

        for (int i = 0; i < macLength - 1; i++)
        {
            Serial.print(helper::byte_to_hex(me->mac_[i], buffer));
            Serial.print(":");
        }

        Serial.println(helper::byte_to_hex(me->mac_[macLength - 1], buffer));
        break;
    }
    default:
        break;
    }

    return true;
}

bool Manager::disconnecting(FSM &fsm, FSM::Reason reason, void *context)
{
    Manager *me = (Manager *)context;

    switch (reason)
    {
    case FSM::Reason::Enter:
        Serial.print("WiFi disconnecting...");
        me->wifi_.disconnect(true);
        break;

    case FSM::Reason::Do:
        Serial.print(".");
        if (!me->wifi_.isConnected())
        {
            fsm.transitionTo(State::Disconnected);
        }
        break;

    case FSM::Reason::Exit:
        Serial.println("done");
        break;
    }

    return true;
}

} // namespace wifi
#include "EventManager.h"

////////////////////////////////////////////////////////////////

using namespace Idis;

EventManager::EventManager()
    : _nextSubscriptionId(1)
    , _callbacks()
{
}

int EventManager::subscribe(EventType eventType, std::function<void(const Event&)> callback)
{
    int id = _nextSubscriptionId++;

    _callbacks[eventType].emplace(id, callback);

    return id;
}

void EventManager::unsubscribe(EventType eventType, int subscriptionId)
{
    const auto eventCallbacks = _callbacks.find(eventType);

    if (eventCallbacks != _callbacks.end()) {
        eventCallbacks->second.erase(subscriptionId);
    }
}

void EventManager::emit(const Event& event)
{
    const auto eventCallbacks = _callbacks.find(event.getEventType());

    if (eventCallbacks == _callbacks.end()) {
        return;
    }

    for (const std::pair<const int, std::function<void(const Event&)>>& callbacks : eventCallbacks->second) {
        callbacks.second(event);
    }
}


// <EOF>


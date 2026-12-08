#include <exception>
#include <iostream>

#include "EventManager.h"

////////////////////////////////////////////////////////////////

using namespace Idis;

EventManager::EventManager()
    : _nextSubscriptionId(1)
    , _callbacks()
    , _allCallbacks()
{
}

int EventManager::subscribe(EventType eventType, std::function<void(const Event&)> callback)
{
    int id = _nextSubscriptionId++;

    _callbacks[eventType].emplace(id, callback);

    return id;
}

int EventManager::subscribeAll(std::function<void(const Event&)> callback)
{
    int id = _nextSubscriptionId++;

    _allCallbacks.emplace(id, callback);

    return id;
}

void EventManager::unsubscribe(EventType eventType, int subscriptionId)
{
    const auto eventCallbacks = _callbacks.find(eventType);

    if (eventCallbacks != _callbacks.end()) {
        eventCallbacks->second.erase(subscriptionId);
    }
}

void EventManager::unsubscribeAll(int subscriptionId)
{
    _allCallbacks.erase(subscriptionId);
}

void EventManager::emit(const Event& event)
{
    for (const auto& subscription : _allCallbacks) {
        try {
            subscription.second(event);
        }
        catch (const std::exception& e) {
            std::cout << "Callback 함수 호출 실패" << std::endl;
        }
        catch (...) {
            std::cout << "Callback 함수 호출 실패. 알 수 없는 예외" << std::endl;
        }
    }

    const auto eventCallbacks = _callbacks.find(event.getEventType());
    if (eventCallbacks == _callbacks.end()) {
        return;
    }

    for (const std::pair<const int, std::function<void(const Event&)>>& callbacks : eventCallbacks->second) {
        try {
            callbacks.second(event);
        }
        catch (const std::exception& e) {
            std::cout << "Callback 함수 호출 실패" << std::endl;
        }
        catch (...) {
            std::cout << "Callback 함수 호출 실패. 알 수 없는 예외" << std::endl;
        }
    }
}


// <EOF>


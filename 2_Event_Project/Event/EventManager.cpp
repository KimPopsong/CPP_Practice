#include <exception>
#include <iostream>

#include "EventManager.h"

////////////////////////////////////////////////////////////////

using namespace Idis;

EventManager::EventManager(Logger& logger)
    : _nextSubscriptionId(1)
    , _logger(logger)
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
            _logger.writeErrorLog(e.what());
        }
        catch (...) {
            _logger.writeErrorLog("알 수 없는 오류");
        }
    }

    // try { // try-catch 비교
    //     for (const auto& subscription : _allCallbacks) {
    //         subscription.second(event);
    //     }
    // }
    // catch (const std::exception& e) {
    //     std::cerr << e.what() << '\n';
    // }
    // catch (const std::exception& e) {
    //     _logger.writeErrorLog(e.what());
    // }
    // catch (...) {
    //     _logger.writeErrorLog("알 수 없는 오류");
    // }

    const auto eventCallbacks = _callbacks.find(event.getEventType());
    if (eventCallbacks == _callbacks.end()) {
        return;
    }

    // for (const std::pair<const int, std::function<void(const Event&)>>& callbacks : eventCallbacks->second) {
    //     try {
    //         callbacks.second(event);
    //     }
    //     catch (const std::exception& e) {
    //         _logger.writeErrorLog(e.what());
    //     }
    //     catch (...) {
    //         _logger.writeErrorLog("알 수 없는 오류");
    //     }
    // }

    try { // try-catch 비교
        for (const std::pair<const int, std::function<void(const Event&)>>& callbacks : eventCallbacks->second) {
            callbacks.second(event);
        }
    }
    catch (const std::exception& e) {
        _logger.writeErrorLog(e.what());
    }
    catch (...) {
        _logger.writeErrorLog("알 수 없는 오류");
    }
}


// <EOF>


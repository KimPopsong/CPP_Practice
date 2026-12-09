#ifndef _EVENT_MANAGER_H
#define _EVENT_MANAGER_H
////////////////////////////////////////////////////////////////

// MS compatible compilers support #pragma once.
#if defined(_MSC_VER) && (_MSC_VER >= 1020)
#pragma once
#endif

#include <functional>
#include <map>

#include "Event.h"
#include "Logger.h"

////////////////////////////////////////////////////////////////

/**
 @namespace Idis

 아이디스 기본 네임스페이스.
 */

namespace Idis {

    class EventManager
    {

        /**
         @name 생성 및 소멸.
         */
        //@{
    public:
        EventManager(Logger& logger);

        /**
         소멸자.
         */
        virtual ~EventManager() = default;
        //@}

        /**
        @name 속성.
        */
        //@{
    private:
        int _nextSubscriptionId = 0;
        Logger& _logger;
        std::map<EventType, std::map<int, std::function<void(const Event&)>>> _callbacks;
        std::map<int, std::function<void(const Event&)>> _allCallbacks;
    public:
        int subscribe(EventType eventType, std::function<void(const Event&)> callback);
        int subscribeAll(std::function<void(const Event&)> callback);
        void unsubscribe(EventType eventType, int subscriptionId);
        void unsubscribeAll(int subscriptionId);
        void emit(const Event& event);
        //@}
    };

} // end of Idis

////////////////////////////////////////////////////////////////
#endif // _EVENT_MANAGER_H


// <EOF>


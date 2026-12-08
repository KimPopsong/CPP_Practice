#ifndef _Alarm_H
#define _Alarm_H
////////////////////////////////////////////////////////////////

// MS compatible compilers support #pragma once.
#if defined(_MSC_VER) && (_MSC_VER >= 1020)
#pragma once
#endif

#include <cstdint>
#include <iostream>
#include <set>
#include <string>

#include "Event.h"

////////////////////////////////////////////////////////////////

/**
 @namespace Idis

 아이디스 기본 네임스페이스.
 */

namespace Idis {

    class Alarm
    {
        /**
        @name 생성 및 소멸.
        */
        //@{
    public:
        /**
         기본 생성자.
         */
        Alarm();

        Alarm(std::int64_t alarmId);

        /**
         소멸자.
         */
        virtual ~Alarm() = default;
        //@}

        /**
        @name 속성.
        */
        //@{
    private:
        std::int64_t _alarmId;
        std::set<std::string> _activeReasons;
    public:
        void activate(std::string activeReason);
        void stop(std::string activeReason);
        //@}
    };

} // end of Idis

////////////////////////////////////////////////////////////////
#endif // _Alarm_H


// <EOF>


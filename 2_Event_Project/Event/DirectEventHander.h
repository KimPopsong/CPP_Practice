#ifndef _DIRECT_EVENT_HANDLER_H
#define _DIRECT_EVENT_HANDLER_H
////////////////////////////////////////////////////////////////

// MS compatible compilers support #pragma once.
#if defined(_MSC_VER) && (_MSC_VER >= 1020)
#pragma once
#endif

#include "Alarm.h"
#include "Camera.h"
#include "Event.h"
#include "Logger.h"
#include "Recorder.h"

////////////////////////////////////////////////////////////////

/**
 @namespace Idis

 아이디스 기본 네임스페이스.
 */

namespace Idis {

    class DirectEventHandler
    {

        /**
        @name 생성 및 소멸.
        */
        //@{
    public:
        /**
         기본 생성자.
         */
        DirectEventHandler() = delete;

        DirectEventHandler(Recorder& recorder, std::map<int, Camera>& cameras, std::map<int, Alarm>& alarms, Logger& logger);

        /**
         소멸자.
         */
        virtual ~DirectEventHandler() = default;
        //@}

        /**
        @name 속성.
        */
        //@{
    private:
        Recorder& _recorder;
        std::map<int, Camera>& _cameras;
        std::map<int, Alarm>& _alarms;
        Logger& _logger;
    public:
        void handleEvent(const Event& event);
        //@}
    };
} // end of Idis

////////////////////////////////////////////////////////////////
#endif // _DIRECT_EVENT_HANDLER_H


// <EOF>

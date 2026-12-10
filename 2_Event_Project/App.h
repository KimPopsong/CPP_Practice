#ifndef _APP_H
#define _APP_H
////////////////////////////////////////////////////////////////

// MS compatible compilers support #pragma once.
#if defined(_MSC_VER) && (_MSC_VER >= 1020)
#pragma once
#endif

#include <map>

#include "Alarm.h"
#include "Camera.h"
#include "DirectEventManager.h"
#include "Event.h"
#include "EventManager.h"
#include "Logger.h"
#include "Recorder.h"

////////////////////////////////////////////////////////////////

/**
 @namespace Idis

 아이디스 기본 네임스페이스.
 */

namespace Idis {

    class App
    {

        /**
         @name 생성 및 소멸.
         */
        //@{
    public:
        /**
         기본 생성자.
         */
        App();

        /**
         소멸자.
         */
        virtual ~App() = default;
        //@}

        /**
        @name 속성.
        */
        //@{
    private:
        std::map<int, Camera> _cameras;
        Recorder _recorder;
        std::map<int, Alarm> _alarms;
        Logger _logger;
        EventManager _eventManager;
        DirectEventManager _directEventManager;
        void registerDevices(int deviceNumber);
        void registerCallbacks();
        int _isDirect = false;                 // 시연용 임시 코드
        int _motionDetectedSubscriptionId = 0; // 시연용 임시 코드
    public:
        void run();
        void receiveEvent(const Event& event);
        void runRandom(); // 시연용 임시 코드
        //@}
    };

} // end of Idis

////////////////////////////////////////////////////////////////
#endif // _APP_H


// <EOF>


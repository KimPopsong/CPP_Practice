#ifndef _LOGGER_H
#define _LOGGER_H
////////////////////////////////////////////////////////////////

// MS compatible compilers support #pragma once.
#if defined(_MSC_VER) && (_MSC_VER >= 1020)
#pragma once
#endif

#include <fstream>
#include <mutex>
#include <string>

#include "Event.h"

////////////////////////////////////////////////////////////////

/**
 @namespace Idis

 아이디스 기본 네임스페이스.
 */

namespace Idis {

    class Logger
    {
        /**
        @name 생성 및 소멸.
        */
        //@{
    public:
        /**
         기본 생성자.
         */
        Logger();

        /**
         소멸자.
         */
        virtual ~Logger() = default;
        //@}

        /**
        @name 속성.
        */
        //@{
    private:
        std::ofstream _file;
        std::mutex _loggerMutexKey;
    public:
        void writeCameraLog(const Event& event);
        void writeAlarmLog(const Event& event, bool isTurnedOnOff);
        void writeErrorLog(const std::string& message);
        //@}
    };

} // end of Idis

////////////////////////////////////////////////////////////////
#endif // _LOGGER_H


// <EOF>


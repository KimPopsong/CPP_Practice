#ifndef _EVENT_H
#define _EVENT_H
////////////////////////////////////////////////////////////////

// MS compatible compilers support #pragma once.
#if defined(_MSC_VER) && (_MSC_VER >= 1020)
#pragma once
#endif

#include <chrono>
#include <cstdint>

////////////////////////////////////////////////////////////////

/**
 @namespace Idis

 아이디스 기본 네임스페이스.
 */

namespace Idis {

    /**
    @name 전방 선언 (Forward Declaration).
    */
    //@{
    enum class EventType;
    //@}

    class Event
    {

        /**
        @name 생성 및 소멸.
        */
        //@{
    public:
        /**
         기본 생성자.
         */
        Event() = delete;

        Event(int64_t cameraId, EventType EventType);

        /**
         소멸자.
         */
        virtual ~Event() = default;
        //@}

        /**
        @name 속성.
        */
        //@{
    private:
        std::int64_t _cameraId;
        EventType _eventType;
        std::chrono::system_clock::time_point _timestamp;
    public:
        EventType getEventType() const;
        std::int64_t getCameraId() const;
        std::chrono::system_clock::time_point getTimestamp() const;
        //@}
    };

    enum class EventType {
        MOTION_DETECTED,
        MOTION_ENDED,
        VIDEO_LOSS,
        VIDEO_RECOVERED,
        VIDEO_BLIND,
        VIDEO_UNBLIND
    };

} // end of Idis

////////////////////////////////////////////////////////////////
#endif // _EVENT_H


// <EOF>


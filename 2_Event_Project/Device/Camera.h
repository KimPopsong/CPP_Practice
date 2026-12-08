#ifndef _CAMERA_H
#define _CAMERA_H
////////////////////////////////////////////////////////////////

// MS compatible compilers support #pragma once.
#if defined(_MSC_VER) && (_MSC_VER >= 1020)
#pragma once
#endif

#include <cstdint>
#include <functional>

#include "Event.h"

////////////////////////////////////////////////////////////////

/**
 @namespace Idis

 아이디스 기본 네임스페이스.
 */

namespace Idis {

    class Camera
    {
        /**
        @name 생성 및 소멸.
        */
        //@{
    public:
        /**
         기본 생성자.
         */
        Camera();

        Camera(std::int64_t cameraId);

        /**
         소멸자.
         */
        virtual ~Camera() = default;
        //@}

        /**
        @name 속성.
        */
        //@{
    private:
        std::int64_t _cameraId;
        std::function<void(const Event&)> _eventCallback;
        void notifyEvent(EventType eventType) const;
    public:
        std::int64_t getCameraId();
        void setEventCallback(std::function<void(const Event&)> callback);
        void simulateMotionDetected() const;
        void simulateMotionEnded() const;
        void simulateVideoLoss() const;
        void simulateVideoRecovered() const;
        void simulateVideoBlind() const;
        void simulateVideoUnblind() const;
        //@}
    };

} // end of Idis

////////////////////////////////////////////////////////////////
#endif // _CAMERA_H


// <EOF>


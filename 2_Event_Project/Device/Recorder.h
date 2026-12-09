#ifndef _Recorder_H
#define _Recorder_H
////////////////////////////////////////////////////////////////

// MS compatible compilers support #pragma once.
#if defined(_MSC_VER) && (_MSC_VER >= 1020)
#pragma once
#endif

#include <cstdint>
#include <iostream>
#include <map>
#include <set>

////////////////////////////////////////////////////////////////

/**
 @namespace Idis

 아이디스 기본 네임스페이스.
 */

namespace Idis {

    class Recorder
    {
        /**
         @name 생성 및 소멸.
         */
        //@{
    public:
        /**
         기본 생성자.
         */
        Recorder();

        /**
         소멸자.
         */
        virtual ~Recorder() = default;
        //@}

        /**
        @name 속성.
        */
        //@{
    private:
        std::map<std::int64_t, std::set<std::string>> _recordingCameras;
    public:
        void startRecording(std::int64_t cameraId, std::string recordReason);
        void endRecording(std::int64_t cameraId, std::string recordReason);
        void startMotionRecording(std::int64_t cameraId);
        void endMotionRecording(std::int64_t cameraId);
        //@}
    };

} // end of Idis

////////////////////////////////////////////////////////////////
#endif // _Recorder_H


// <EOF>


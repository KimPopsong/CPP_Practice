#include "Logger.h"

#include <chrono>
#include <ctime>
#include <iomanip>
#include <sstream>

////////////////////////////////////////////////////////////////

using namespace Idis;

/**
@namespace unnamed

익명 네임스페이스.
충돌 방지와 캡슐화 및 내부 구현 은닉 목적.
*/

namespace {

    std::string convertToEventName(const EventType& eventType)
    {
        switch (eventType) {
        case EventType::MOTION_DETECTED:
            return "MOTION_DETECTED";
        case EventType::MOTION_ENDED:
            return "MOTION_ENDED";
        case EventType::VIDEO_LOSS:
            return "VIDEO_LOSS";
        case EventType::VIDEO_RECOVERED:
            return "VIDEO_RECOVERED";
        case EventType::VIDEO_BLIND:
            return "VIDEO_BLIND";
        case EventType::VIDEO_UNBLIND:
            return "VIDEO_UNBLIND";
        }

        return "UNKNOWN";
    }

    std::string getTimestamp()
    {
        const std::time_t timestamp = std::chrono::system_clock::to_time_t(std::chrono::system_clock::now());
        const std::tm* localTime = std::localtime(&timestamp);

        if (nullptr == localTime) {
            return "시간 변환 실패";
        }

        std::ostringstream formatted;
        formatted << std::put_time(localTime, "%Y-%m-%d %H:%M:%S");

        return formatted.str();
    }

    std::string getTimestamp(const Event& event)
    {
        const std::time_t timestamp = std::chrono::system_clock::to_time_t(event.getTimestamp());
        const std::tm* localTime = std::localtime(&timestamp);

        if (nullptr == localTime) {
            return "시간 변환 실패";
        }

        std::ostringstream formatted;
        formatted << std::put_time(localTime, "%Y-%m-%d %H:%M:%S");

        return formatted.str();
    }

} // end of unnamed

Logger::Logger()
    : _file("event.log", std::ios::out | std::ios::trunc)
    , _loggerMutexKey()
{
    if (!_file) {
        throw std::runtime_error("event.log 파일을 열 수 없습니다.");
    }
}

void Logger::writeCameraLog(const Event& event)
{
    const std::lock_guard<std::mutex> lock(_loggerMutexKey);

    _file << getTimestamp(event) << " " << event.getCameraId() << "번 카메라 " << convertToEventName(event.getEventType()) << " 이벤트 발생" << std::endl;
}

void Logger::writeAlarmLog(const Event& event, bool isTurnedOnOff)
{
    const std::lock_guard<std::mutex> lock(_loggerMutexKey);

    _file << getTimestamp(event) << " " << event.getCameraId() << "번 알람 " << (isTurnedOnOff ? "시작" : "종료") << std::endl;
}

void Logger::writeErrorLog(const std::string& message)
{
    const std::lock_guard<std::mutex> lock(_loggerMutexKey);

    _file << getTimestamp() << " [ERROR] : " << message << std::endl;
}


// <EOF>


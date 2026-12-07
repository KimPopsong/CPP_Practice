#include "Event.h"

////////////////////////////////////////////////////////////////

using namespace Idis;

Event::Event(int64_t cameraId, EventType eventType)
    : _cameraId(cameraId)
    , _eventType(eventType)
    , _timestamp()
{
    _timestamp = std::chrono::system_clock::now();
}

EventType Event::getEventType() const
{
    return _eventType;
}

std::int64_t Event::getCameraId() const
{
    return _cameraId;
}

std::chrono::system_clock::time_point Event::getTimestamp() const
{
    return _timestamp;
}


// <EOF>


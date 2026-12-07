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


// <EOF>


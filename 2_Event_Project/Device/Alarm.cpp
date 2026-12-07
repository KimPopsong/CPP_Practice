#include "Alarm.h"

////////////////////////////////////////////////////////////////

using namespace Idis;

Alarm::Alarm()
    : _alarmId()
    , _activeReasons()
{
}

Alarm::Alarm(std::int64_t alarmId)
    : _alarmId(alarmId)
    , _activeReasons()
{
}

void Alarm::activate(EventType eventType)
{
    
}

void Alarm::stop(EventType eventType)
{
}


// <EOF>


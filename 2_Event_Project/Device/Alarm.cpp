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

bool Alarm::activate(std::string activeReason)
{
    bool isTurnedOn = false;

    if (0 == _activeReasons.size()) {
        isTurnedOn = true;
        std::cout << _alarmId << "번 알람 시작" << std::endl;
    }

    _activeReasons.emplace(activeReason);

    return isTurnedOn;
}

bool Alarm::stop(std::string activeReason)
{
    bool isTurnedOff = false;

    if (_activeReasons.erase(activeReason) != 0 && _activeReasons.empty()) {
        isTurnedOff = true;
        std::cout << _alarmId << "번 알람 종료" << std::endl;
    }

    return isTurnedOff;
}


// <EOF>


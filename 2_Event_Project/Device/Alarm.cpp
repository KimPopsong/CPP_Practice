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

void Alarm::activate(std::string activeReason)
{
    if (0 == _activeReasons.size()) {
        std::cout << _alarmId << "번 알람 시작" << std::endl;
    }

    _activeReasons.emplace(activeReason);
}

void Alarm::stop(std::string activeReason)
{
    if (_activeReasons.erase(activeReason) != 0 && _activeReasons.empty()) {
        std::cout << _alarmId << "번 알람 종료" << std::endl;
    }
}


// <EOF>


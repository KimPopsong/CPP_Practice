#include "App.h"

////////////////////////////////////////////////////////////////

using namespace Idis;

App::App()
    : _eventManager()
    , _cameras()
    , _recorder()
    , _alarms()
    , _logger()
{
    for (int i = 1; i <= 8; i++) {
        _cameras.try_emplace(i, i);
        _alarms.try_emplace(i, i);
    }

    _eventManager.subscribe(
        EventType::MOTION_DETECTED,
        [this](const Event& event) {
            const std::string eventKey = "MOTION : camera-" + std::to_string(event.getCameraId());

            // for (const auto& camera : _cameras) {
            //     _recorder.startRecording(camera.first, eventKey);
            // }

            _recorder.startRecording(event.getCameraId(), eventKey);
        });

    _eventManager.subscribe(
        EventType::MOTION_ENDED,
        [this](const Event& event) {
            const std::string eventKey = "MOTION : camera-" + std::to_string(event.getCameraId());

            // for (const auto& camera : _cameras) {
            //     _recorder.endRecording(camera.first, eventKey);
            // }

            _recorder.endRecording(event.getCameraId(), eventKey);
        });

    _eventManager.subscribeAll([this](const Idis::Event& event) {
        _logger.writeRecordingLog(event);
    });
}

void App::run()
{
    receiveEvent(Idis::Event(3, Idis::EventType::MOTION_DETECTED));
    receiveEvent(Idis::Event(4, Idis::EventType::MOTION_DETECTED));
    receiveEvent(Idis::Event(5, Idis::EventType::MOTION_DETECTED));

    receiveEvent(Idis::Event(3, Idis::EventType::MOTION_ENDED));
    receiveEvent(Idis::Event(5, Idis::EventType::MOTION_ENDED));
}

void App::receiveEvent(const Event& event)
{
    _eventManager.emit(event);
}


// <EOF>


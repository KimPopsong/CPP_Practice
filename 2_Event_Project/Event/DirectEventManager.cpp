#include "DirectEventManager.h"

////////////////////////////////////////////////////////////////

using namespace Idis;

DirectEventManager::DirectEventManager(Recorder& recorder, std::map<int, Camera>& cameras, std::map<int, Alarm>& alarms, Logger& logger)
    : _recorder(recorder)
    , _cameras(cameras)
    , _alarms(alarms)
    , _logger(logger)
{
}

void DirectEventManager::handleEvent(const Event& event)
{
    _logger.writeCameraLog(event);

    const auto cameraId = event.getCameraId();

    switch (event.getEventType()) {
    case EventType::MOTION_DETECTED: {
        const std::string eventKey = "MOTION : camera-" + std::to_string(cameraId);
        _recorder.startMotionRecording(cameraId); // 직접 호출

        const auto alarm = _alarms.find(cameraId);
        if (alarm != _alarms.end() && alarm->second.activate(eventKey)) {
            _logger.writeAlarmLog(event, true);
        }
        break;
    }
    case EventType::MOTION_ENDED: {
        const std::string eventKey = "MOTION : camera-" + std::to_string(cameraId);
        _recorder.endMotionRecording(cameraId); // 직접 호출

        const auto alarm = _alarms.find(cameraId);
        if (alarm != _alarms.end() && alarm->second.stop(eventKey)) {
            _logger.writeAlarmLog(event, false);
        }
        break;
    }
    case EventType::VIDEO_LOSS: {
        const std::string eventKey = "VIDEO : camera-" + std::to_string(cameraId);

        const auto alarm = _alarms.find(cameraId);
        if (alarm != _alarms.end() && alarm->second.activate(eventKey)) {
            _logger.writeAlarmLog(event, true);
        }
        break;
    }
    case EventType::VIDEO_RECOVERED: {
        const std::string eventKey = "VIDEO : camera-" + std::to_string(cameraId);

        const auto alarm = _alarms.find(cameraId);
        if (alarm != _alarms.end() && alarm->second.stop(eventKey)) {
            _logger.writeAlarmLog(event, false);
        }
        break;
    }
    case EventType::VIDEO_BLIND: {
        const std::string eventKey = "BLIND : camera-" + std::to_string(cameraId);

        for (const auto& camera : _cameras) {
            _recorder.startRecording(camera.first, eventKey);
        }

        const auto alarm = _alarms.find(cameraId);
        if (alarm != _alarms.end() && alarm->second.activate(eventKey)) {
            _logger.writeAlarmLog(event, true);
        }
        break;
    }
    case EventType::VIDEO_UNBLIND: {
        const std::string eventKey = "BLIND : camera-" + std::to_string(cameraId);

        for (const auto& camera : _cameras) {
            _recorder.endRecording(camera.first, eventKey);
        }

        const auto alarm = _alarms.find(cameraId);
        if (alarm != _alarms.end() && alarm->second.stop(eventKey)) {
            _logger.writeAlarmLog(event, false);
        }
        break;
    }
    }
}


// <EOF>

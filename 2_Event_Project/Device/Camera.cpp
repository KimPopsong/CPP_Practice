#include <utility>

#include "Camera.h"

////////////////////////////////////////////////////////////////

using namespace Idis;

Camera::Camera()
    : _cameraId()
    , _eventCallback()
{
}

Camera::Camera(std::int64_t cameraId)
    : _cameraId(cameraId)
    , _eventCallback()
{
}

void Camera::notifyEvent(EventType eventType) const
{
    if (_eventCallback) {
        const Event event(_cameraId, eventType);
        _eventCallback(event);
    }
}

std::int64_t Camera::getCameraId()
{
    return _cameraId;
}

void Camera::setEventCallback(std::function<void(const Event&)> callback)
{
    _eventCallback = std::move(callback);
}

void Camera::simulateMotionDetected() const
{
    notifyEvent(EventType::MOTION_DETECTED);
}

void Camera::simulateMotionEnded() const
{
    notifyEvent(EventType::MOTION_ENDED);
}


// <EOF>


#include "Camera.h"

////////////////////////////////////////////////////////////////

using namespace Idis;

Camera::Camera()
    : _cameraId()
{
}

Camera::Camera(std::int64_t cameraId)
    : _cameraId(cameraId)
{
}

std::int64_t Camera::getCameraId()
{
    return _cameraId;
}

// <EOF>


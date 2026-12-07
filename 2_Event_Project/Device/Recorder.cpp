#include "Recorder.h"

////////////////////////////////////////////////////////////////

using namespace Idis;

Recorder::Recorder()
    : _recordingCameras()
{
}

void Recorder::startRecording(std::int64_t cameraId, std::string recordReason)
{
    auto camera = _recordingCameras.find(cameraId);

    if (camera == _recordingCameras.end()) {
        _recordingCameras[cameraId].insert(recordReason);
        std::cout << cameraId << "번 카메라 녹화 시작" << std::endl;
    }
    else {
        camera->second.insert(recordReason);
    }
}

void Recorder::endRecording(std::int64_t cameraId, std::string recordReason)
{
    auto camera = _recordingCameras.find(cameraId);

    if (camera == _recordingCameras.end()) {
        return;
    }

    auto& reasons = camera->second;
    if (reasons.erase(recordReason) != 0 && reasons.empty()) {
        _recordingCameras.erase(camera);
        std::cout << cameraId << "번 카메라 녹화 종료" << std::endl;
    }
}


// <EOF>


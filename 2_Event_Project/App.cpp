#include <chrono>
#include <iostream>
#include <random>
#include <stdexcept>
#include <thread>

#include "App.h"

////////////////////////////////////////////////////////////////

using namespace Idis;

/**
@namespace unnamed

익명 네임스페이스.
충돌 방지와 캡슐화 및 내부 구현 은닉 목적.
*/

namespace {

    int getRandomNumber(int from, int to)
    {
        static std::mt19937 gen(std::random_device{}());
        std::uniform_int_distribution<int> dist(from, to);

        return dist(gen);
    }

} // end of unnamed

App::App()
    : _cameras()
    , _recorder()
    , _alarms()
    , _logger()
    , _eventManager(_logger)
    , _directEventManager(_recorder, _cameras, _alarms, _logger)
    , _isDirect()
    , _motionDetectedSubscriptionId()
{
    registerDevices(8);
    registerCallbacks();
}

void App::registerDevices(int deviceNumber)
{
    for (int i = 1; i <= deviceNumber; i++) {
        auto camera = _cameras.try_emplace(i, i).first;
        _alarms.try_emplace(i, i);

        camera->second.setEventCallback([this](const Event& event) {
            receiveEvent(event);
        });
    }
}

void App::registerCallbacks()
{
    _eventManager.subscribe(EventType::MOTION_DETECTED, [this](const Event& event) {
        if (event.getCameraId() == 1) {
            throw std::runtime_error("1번 카메라 오류 발생");
        }

        _recorder.startMotionRecording(event.getCameraId());
    });

    _motionDetectedSubscriptionId = _eventManager.subscribe(EventType::MOTION_DETECTED, [this](const Event& event) {
        const std::string eventKey = "MOTION : camera-" + std::to_string(event.getCameraId());
        const auto alarm = _alarms.find(event.getCameraId());
        if (alarm != _alarms.end() && alarm->second.activate(eventKey)) {
            _logger.writeAlarmLog(event, true);
        }
    });

    _eventManager.subscribe(EventType::MOTION_ENDED, [this](const Event& event) {
        _recorder.endMotionRecording(event.getCameraId());
    });

    _eventManager.subscribe(EventType::MOTION_ENDED, [this](const Event& event) {
        const std::string eventKey = "MOTION : camera-" + std::to_string(event.getCameraId());

        const auto alarm = _alarms.find(event.getCameraId());
        if (alarm != _alarms.end() && alarm->second.stop(eventKey)) {
            _logger.writeAlarmLog(event, false);
        }
    });

    _eventManager.subscribe(EventType::VIDEO_LOSS, [this](const Event& event) {
        const std::string eventKey = "VIDEO : camera-" + std::to_string(event.getCameraId());

        const auto alarm = _alarms.find(event.getCameraId());
        if (alarm != _alarms.end() && alarm->second.activate(eventKey)) {
            _logger.writeAlarmLog(event, true);
        }
    });

    _eventManager.subscribe(EventType::VIDEO_RECOVERED, [this](const Event& event) {
        const std::string eventKey = "VIDEO : camera-" + std::to_string(event.getCameraId());

        const auto alarm = _alarms.find(event.getCameraId());
        if (alarm != _alarms.end() && alarm->second.stop(eventKey)) {
            _logger.writeAlarmLog(event, false);
        }
    });

    _eventManager.subscribe(EventType::VIDEO_BLIND, [this](const Event& event) {
        const std::string eventKey = "BLIND : camera-" + std::to_string(event.getCameraId());

        for (const auto& camera : _cameras) {
            _recorder.startRecording(camera.first, eventKey);
        }

        const auto alarm = _alarms.find(event.getCameraId());
        if (alarm != _alarms.end() && alarm->second.activate(eventKey)) {
            _logger.writeAlarmLog(event, true);
        }
    });

    _eventManager.subscribe(EventType::VIDEO_UNBLIND, [this](const Event& event) {
        const std::string eventKey = "BLIND : camera-" + std::to_string(event.getCameraId());

        for (const auto& camera : _cameras) {
            _recorder.endRecording(camera.first, eventKey);
        }

        const auto alarm = _alarms.find(event.getCameraId());
        if (alarm != _alarms.end() && alarm->second.stop(eventKey)) {
            _logger.writeAlarmLog(event, false);
        }
    });

    _eventManager.subscribeAll([this](const Idis::Event& event) {
        _logger.writeCameraLog(event);
    });
}

void App::run()
{
    bool isRandom;
    std::cout << "Random 이벤트 여부 : ";
    std::cin >> isRandom;

    if (isRandom) {
        runRandom();

        return;
    }

    std::cout << "직접 호출 여부 선택" << std::endl;
    std::cout << "1 : 직접 호출 / 2 : 콜백 호출 / 선택 : ";
    std::cin >> _isDirect;

    do {
        int cameraId = 0;
        std::cout << "카메라 선택 : ";
        std::cin >> cameraId;

        int event = 0;
        std::cout << "이벤트 선택 : ";
        std::cin >> event;

        if (cameraId == 0 || event == 0) {
            break;
        }

        switch (event) {
        case 1:
            std::cout << " 이벤트 : " << "MOTION_DETECTED" << std::endl;
            std::thread([this, cameraId]() {
                _cameras.at(cameraId).simulateMotionDetected();
                std::this_thread::sleep_for(std::chrono::seconds(5));
                _cameras.at(cameraId).simulateMotionEnded();
            }).detach();
            break;
        case 2:
            std::thread([this, cameraId]() {
                std::cout << " 이벤트 : " << "VIDEO_LOSS" << std::endl;
                _cameras.at(cameraId).simulateVideoLoss();
                std::this_thread::sleep_for(std::chrono::seconds(5));
                _cameras.at(cameraId).simulateVideoRecovered();
            }).detach();
            break;
        case 3:
            std::thread([this, cameraId]() {
                std::cout << " 이벤트 : " << "VIDEO_BLIND" << std::endl;
                _cameras.at(cameraId).simulateVideoBlind();
                std::this_thread::sleep_for(std::chrono::seconds(5));
                _cameras.at(cameraId).simulateVideoUnblind();
            }).detach();
            break;
        case 4:
            std::cout << "모션 이벤트 알람 구독 해제" << std::endl;
            _eventManager.unsubscribe(EventType::MOTION_DETECTED, _motionDetectedSubscriptionId);
            break;
        default:
            break;
        }
    } while (true);
}

void App::receiveEvent(const Event& event)
{
    if (_isDirect == 1) {
        _directEventManager.handleEvent(event); // 직접 호출
    }
    else {
        _eventManager.emit(event); // 콜백
    }
}

void App::runRandom()
{
    do {
        int cameraId = getRandomNumber(1, 8);
        int event = getRandomNumber(1, 3);

        std::cout << "카메라 : " << cameraId;

        switch (event) {
        case 1:
            std::cout << " 이벤트 : " << "MOTION_DETECTED" << std::endl;
            std::thread([this, cameraId]() {
                _cameras.at(cameraId).simulateMotionDetected();
                std::this_thread::sleep_for(std::chrono::seconds(5));
                _cameras.at(cameraId).simulateMotionEnded();
            }).detach();
            break;
        case 2:
            std::thread([this, cameraId]() {
                std::cout << " 이벤트 : " << "VIDEO_LOSS" << std::endl;
                _cameras.at(cameraId).simulateVideoLoss();
                std::this_thread::sleep_for(std::chrono::seconds(5));
                _cameras.at(cameraId).simulateVideoRecovered();
            }).detach();
            break;
        case 3:
            std::thread([this, cameraId]() {
                std::cout << " 이벤트 : " << "VIDEO_BLIND" << std::endl;
                _cameras.at(cameraId).simulateVideoBlind();
                std::this_thread::sleep_for(std::chrono::seconds(5));
                _cameras.at(cameraId).simulateVideoUnblind();
            }).detach();
            break;
        default:
            break;
        }

        std::this_thread::sleep_for(std::chrono::seconds(3));
    } while (true);
}

// <EOF>


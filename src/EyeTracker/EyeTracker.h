//
// Created by Harry Skerritt on 19/10/2026.
//

#ifndef EYETRACKER_H
#define EYETRACKER_H
#include <memory>

#include "../CustomTrackingListener/CustomTrackingListener.h"
#include "eyeware/beam_eye_tracker.h"


class EyeTracker {
public:
    EyeTracker(const char* name, eyeware::beam_eye_tracker::ViewportGeometry viewport_geometry);
    ~EyeTracker();

    eyeware::beam_eye_tracker::API* GetAPI() const { return m_api.get(); }

    void StartTracking(bool autostart = false);

    CustomTrackingListener* GetListener() const { return m_tracking_listener.get(); }

private:
    std::unique_ptr<eyeware::beam_eye_tracker::API> m_api;
    std::unique_ptr<CustomTrackingListener> m_tracking_listener;
    eyeware::beam_eye_tracker::TRACKING_LISTENER_HANDLE m_tracking_listener_handle{};
};



#endif //EYETRACKER_H

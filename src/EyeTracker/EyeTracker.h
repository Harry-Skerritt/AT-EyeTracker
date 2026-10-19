//
// Created by Harry Skerritt on 19/10/2026.
//

#ifndef EYETRACKER_H
#define EYETRACKER_H
#include <memory>

#include "eyeware/beam_eye_tracker.h"


class EyeTracker {
public:
    EyeTracker(const char* name, eyeware::beam_eye_tracker::ViewportGeometry viewport_geometry);
    ~EyeTracker() = default;

    eyeware::beam_eye_tracker::API* GetAPI() const { return api.get(); }

private:
    std::unique_ptr<eyeware::beam_eye_tracker::API> api;
};



#endif //EYETRACKER_H

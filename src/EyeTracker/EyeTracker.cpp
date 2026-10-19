//
// Created by Harry Skerritt on 19/10/2026.
//

#include "EyeTracker.h"

#include <iostream>
#include <__ostream/basic_ostream.h>

EyeTracker::EyeTracker(const char *name, eyeware::beam_eye_tracker::ViewportGeometry viewport_geometry) {
    try {
        api = std::make_unique<eyeware::beam_eye_tracker::API>(
            name, viewport_geometry
        );
    } catch (const std::exception &e) {
        std::cerr << "SDK Init Failed: " << e.what() << std::endl;
        throw std::runtime_error("EyeTracker Constructor failed");
    }
}

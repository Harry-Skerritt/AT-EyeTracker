//
// Created by Harry Skerritt on 19/10/2026.
//

#include "EyeTracker.h"

#include <iostream>
#include <__ostream/basic_ostream.h>

EyeTracker::EyeTracker(const char *name, eyeware::beam_eye_tracker::ViewportGeometry viewport_geometry) {
    try {
        m_api = std::make_unique<eyeware::beam_eye_tracker::API>(
            name, viewport_geometry
        );
    } catch (const std::exception &e) {
        std::cerr << "SDK Init Failed: " << e.what() << std::endl;
        throw std::runtime_error("EyeTracker Constructor failed");
    }
}

EyeTracker::~EyeTracker() {
    m_api->stop_receiving_tracking_data_on_listener(m_tracking_listener_handle);
}

void EyeTracker::StartTracking(bool autostart) {
    if (!m_api) return;

    if (autostart) {
        m_api->attempt_starting_the_beam_eye_tracker();
    }

    m_tracking_listener = std::make_unique<CustomTrackingListener>(m_api->get_tracking_data_reception_status());

    if (m_tracking_listener) {
        m_tracking_listener_handle = m_api->start_receiving_tracking_data_on_listener(m_tracking_listener.get());
        std::cout << "EyeTracker started listening..." << std::endl;
    } else {
        throw std::runtime_error("EyeTracker::StartTracking failed due to invalid listener");
    }
}


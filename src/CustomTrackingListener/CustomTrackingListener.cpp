//
// Created by Harry Skerritt on 19/10/2026.
//

#include "CustomTrackingListener.h"
#include <iostream>
#include "../Tools/types.h"

CustomTrackingListener::CustomTrackingListener(eyeware::beam_eye_tracker::TrackingDataReceptionStatus status)
    : m_previous_status(status), m_last_gase(0, 0) {
}


void CustomTrackingListener::on_tracking_data_reception_status_changed(
    eyeware::beam_eye_tracker::TrackingDataReceptionStatus status)
{
    if (status != m_previous_status) {
        std::string status_str;
        {
            std::lock_guard<std::mutex> lock(m_mutex);
            switch (status) {
                case eyeware::beam_eye_tracker::TrackingDataReceptionStatus::RECEIVING_TRACKING_DATA:
                    status_str = "Receiving tracking data";
                    m_is_receiving_data = true;
                    break;
                case eyeware::beam_eye_tracker::TrackingDataReceptionStatus::NOT_RECEIVING_TRACKING_DATA:
                    status_str = "Not receiving tracking data";
                    m_is_receiving_data = false;
                    break;
                case eyeware::beam_eye_tracker::TrackingDataReceptionStatus::ATTEMPTING_TRACKING_AUTO_START:
                    status_str = "Attempting to auto-start tracking ";
                    m_is_receiving_data = false;
                    break;
            }
            m_previous_status = status;
        }

#ifdef DEBUG_MODE
        std::cout << "Tracking data reception status changed. New Status: " << status_str << std::endl;
#endif
    }

}

void CustomTrackingListener::on_tracking_state_set_update(
    const eyeware::beam_eye_tracker::TrackingStateSet &tracking_state_set,
    const eyeware::beam_eye_tracker::Timestamp timestamp)
{
    const auto& user_state = tracking_state_set.user_state();

    Vector2Int new_gaze = {
        user_state.unified_screen_gaze.point_of_regard.x,
        user_state.unified_screen_gaze.point_of_regard.y
    };

    {
        std::lock_guard<std::mutex> lock(m_mutex);
        m_last_gase = new_gaze;
    }
}

Vector2Int CustomTrackingListener::GetLatestGaze() const {
    std::lock_guard<std::mutex> lock(m_mutex);
    return m_last_gase;
}

bool CustomTrackingListener::IsReceivingData() const {
    std::lock_guard<std::mutex> lock(m_mutex);
    return m_is_receiving_data;
}




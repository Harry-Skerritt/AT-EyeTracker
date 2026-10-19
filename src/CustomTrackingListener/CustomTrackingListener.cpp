//
// Created by Harry Skerritt on 19/10/2026.
//

#include "CustomTrackingListener.h"
#include <iostream>

CustomTrackingListener::CustomTrackingListener(eyeware::beam_eye_tracker::TrackingDataReceptionStatus status) : m_previous_status(status){

}


void CustomTrackingListener::on_tracking_data_reception_status_changed(
    eyeware::beam_eye_tracker::TrackingDataReceptionStatus status)
{
    std::string status_str;
    switch (status) {
        case eyeware::beam_eye_tracker::TrackingDataReceptionStatus::RECEIVING_TRACKING_DATA:
            status_str = "Receiving tracking data";
            break;
        case eyeware::beam_eye_tracker::TrackingDataReceptionStatus::NOT_RECEIVING_TRACKING_DATA:
            status_str = "Not receiving tracking data";
            break;
        case eyeware::beam_eye_tracker::TrackingDataReceptionStatus::ATTEMPTING_TRACKING_AUTO_START:
            status_str = "Attempting to start tracking auto-start";
            break;
    }

    std::cout << "Tracking data reception status changed. New Status: " << status_str << std::endl;
    m_previous_status = status;
}

void CustomTrackingListener::on_tracking_state_set_update(
    const eyeware::beam_eye_tracker::TrackingStateSet &tracking_state_set,
    const eyeware::beam_eye_tracker::Timestamp timestamp)
{
    const auto& user_state = tracking_state_set.user_state();
    std::cout << "[Async] User Looking At: "
            << user_state.unified_screen_gaze.point_of_regard.x << ", "
            << user_state.unified_screen_gaze.point_of_regard.x << std::endl;

}


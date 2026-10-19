//
// Created by Harry Skerritt on 19/10/2026.
//

#ifndef CUSTOMTRACKINGLISTENER_H
#define CUSTOMTRACKINGLISTENER_H

#include <eyeware/beam_eye_tracker.h>


class CustomTrackingListener : public eyeware::beam_eye_tracker::TrackingListener {
public:
    CustomTrackingListener(eyeware::beam_eye_tracker::TrackingDataReceptionStatus status);

    void on_tracking_data_reception_status_changed(eyeware::beam_eye_tracker::TrackingDataReceptionStatus status) override;
    void on_tracking_state_set_update(const eyeware::beam_eye_tracker::TrackingStateSet &tracking_state_set, const eyeware::beam_eye_tracker::Timestamp timestamp) override;

private:
    eyeware::beam_eye_tracker::TrackingDataReceptionStatus m_previous_status =
        eyeware::beam_eye_tracker::TrackingDataReceptionStatus::NOT_RECEIVING_TRACKING_DATA;
};



#endif //CUSTOMTRACKINGLISTENER_H

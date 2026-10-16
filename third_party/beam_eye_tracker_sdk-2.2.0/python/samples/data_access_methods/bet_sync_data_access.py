# Copyright (c) 2025, Eyeware Tech SA.
#
# All rights reserved.
#
# This sample demonstrates how to use the synchronous data access method.
#
# Synchronous data access is convenient in case you want to get a TrackingStateSet at low
# latency, and it is fine to block the thread while waiting for data updates.
#
# Note on the in-game camera signal: if your end goal is to feed an in-game camera from the
# smoothed sim camera output, prefer API.sample_smooth_sim_game_camera_state called from your
# render loop over reading TrackingStateSet.sim_game_camera_state(). The former is smoothed at
# the rate the consumer queries; the latter is a snapshot at the tracking rate. The
# TrackingStateSet path remains valid for other data (user state, HUD signals, foveated
# rendering) and is illustrated here for completeness.
import sys
import os

sys.path.append(os.path.join(os.path.dirname(__file__), ".."))

import bet_add_to_python_path

from eyeware import beam_eye_tracker
from bet_sample_utils import (
    create_bet_api_or_exit,
    print_tracking_data_reception_status,
    print_latest_tracking_state_set,
    print_sim_game_camera_state,
    print_tracking_data_reception_status_if_changed,
)


def main():
    # Initialize API with empty viewport geometry
    viewport_geometry = beam_eye_tracker.ViewportGeometry()
    viewport_geometry.point_00 = beam_eye_tracker.Point(0, 0)
    viewport_geometry.point_11 = beam_eye_tracker.Point(0, 0)

    bet_api = create_bet_api_or_exit("Python Sync Sample", viewport_geometry)

    # We hold a timestamp instance useful to sync the data reception
    last_update_timestamp_sec = beam_eye_tracker.NULL_DATA_TIMESTAMP()

    last_received_tracking_state_set = None
    previous_status = bet_api.get_tracking_data_reception_status()
    print_tracking_data_reception_status(previous_status)

    count = 0
    # Access 1 minute of data (assuming a 30fps webcam)
    while count < 30 * 60:
        wait_timeout_ms = 1000

        # Follow up with the status of the tracking data reception
        status = bet_api.get_tracking_data_reception_status()
        print_tracking_data_reception_status_if_changed(previous_status, status)
        previous_status = status

        # Wait for a new frame. If this function returns true, then there is a new frame and
        # last_update_timestamp_sec is updated
        if bet_api.wait_for_new_tracking_state_set(last_update_timestamp_sec, wait_timeout_ms):
            # This is how we access the latest TrackingStateSet
            last_received_tracking_state_set = bet_api.get_latest_tracking_state_set()
            print_latest_tracking_state_set(last_received_tracking_state_set, last_update_timestamp_sec)

            # The SimGameCameraState held by the TrackingStateSet is a snapshot at the tracking
            # rate. For an in-game camera consumer it is preferable to query
            # bet_api.sample_smooth_sim_game_camera_state() from the render loop instead.
            print_sim_game_camera_state(
                bet_api, last_received_tracking_state_set.sim_game_camera_state()
            )
            count += 1


if __name__ == "__main__":
    main()

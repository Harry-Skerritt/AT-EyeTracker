# Copyright (c) 2025, Eyeware Tech SA.
#
# All rights reserved.
#
# This sample demonstrates how to use the polling data access method.
#
# The polling pattern is well suited for loops already driven by an external event (for example,
# a game's frame loop). Note that for an in-game camera consumer, the recommended pattern is to
# query API.sample_smooth_sim_game_camera_state on each iteration of the consumer's loop,
# independently of whether a new TrackingStateSet has arrived. This sample interleaves both:
# polling TrackingStateSet for user state, HUD and foveated rendering data, and sampling the
# smoothed sim camera state on every iteration.
import sys
import os

sys.path.append(os.path.join(os.path.dirname(__file__), ".."))

import bet_add_to_python_path

import time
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

    bet_api = create_bet_api_or_exit("Python Polling Sample", viewport_geometry)

    # We hold a timestamp instance useful to sync the data reception
    last_update_timestamp_sec = beam_eye_tracker.NULL_DATA_TIMESTAMP()

    last_received_tracking_state_set = None
    previous_status = bet_api.get_tracking_data_reception_status()
    print_tracking_data_reception_status(previous_status)

    count = 0
    # Access 1 minute of data (assuming a 10fps events)
    while count < 10 * 60:
        # Follow up with the status of the tracking data reception
        status = bet_api.get_tracking_data_reception_status()
        print_tracking_data_reception_status_if_changed(previous_status, status)
        previous_status = status

        # Polling for new data follows the synchronous data access method, but with a timeout of
        # 0ms. This means that the function will return immediately.
        # Similarly, last_update_timestamp_sec is updated in case of new data.
        if bet_api.wait_for_new_tracking_state_set(last_update_timestamp_sec, 0):
            # This is how we access the latest TrackingStateSet
            last_received_tracking_state_set = bet_api.get_latest_tracking_state_set()
            print_latest_tracking_state_set(last_received_tracking_state_set, last_update_timestamp_sec)
            count += 1

        # Sample the smoothed sim game camera state on every loop iteration, regardless of
        # whether a new TrackingStateSet has arrived. This is the recommended access pattern
        # for an in-game camera consumer.
        sim_game_camera_state_for_render_frame = bet_api.sample_smooth_sim_game_camera_state()
        print_sim_game_camera_state(bet_api, sim_game_camera_state_for_render_frame)

        # To simulate an "external event" driving this thread at 10fps, we sleep 100ms to simulate
        # a thread loop driven by other events.
        time.sleep(0.1)


if __name__ == "__main__":
    main()

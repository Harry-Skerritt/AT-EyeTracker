/**
 * Copyright (c) 2026, Eyeware Tech SA.
 *
 * All rights reserved.
 */
import {
  createSession,
  printLatestTrackingStateSet,
  printSimGameCameraState,
  printTrackingDataReceptionStatus,
  printTrackingDataReceptionStatusIfChanged,
} from "../beam_sample_utils.js";

export async function runSyncDataAccessSample(log, shouldStop) {
  const api = await createSession("Wait JavaScript Sample");
  let previousStatus = api.getTrackingDataReceptionStatus();

  log.write("Running wait data access sample.");
  log.write("Browser JavaScript waits asynchronously so the page remains responsive.");
  printTrackingDataReceptionStatus(api, log, previousStatus);

  try {
    const endTimeMs = performance.now() + 30_000;
    while (!shouldStop() && performance.now() < endTimeMs) {
      const status = api.getTrackingDataReceptionStatus();
      printTrackingDataReceptionStatusIfChanged(api, log, previousStatus, status);
      previousStatus = status;

      if (await api.waitForNewTrackingStateSet(1000)) {
        const trackingStateSet = api.getLastTrackingStateSet();
        printLatestTrackingStateSet(log, trackingStateSet);
        printSimGameCameraState(api, log, trackingStateSet.sim_game_camera_state);
      }
    }
  } finally {
    api.destroy();
  }
}

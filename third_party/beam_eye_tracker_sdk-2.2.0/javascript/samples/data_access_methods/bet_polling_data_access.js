/**
 * Copyright (c) 2026, Eyeware Tech SA.
 *
 * All rights reserved.
 */
import {
  createSession,
  delay,
  printLatestTrackingStateSet,
  printSimGameCameraState,
  printTrackingDataReceptionStatus,
  printTrackingDataReceptionStatusIfChanged,
} from "../beam_sample_utils.js";

export async function runPollingDataAccessSample(log, shouldStop) {
  const api = await createSession("Polling JavaScript Sample");
  let previousStatus = api.getTrackingDataReceptionStatus();

  log.write("Running polling data access sample.");
  printTrackingDataReceptionStatus(api, log, previousStatus);

  try {
    const endTimeMs = performance.now() + 60_000;
    while (!shouldStop() && performance.now() < endTimeMs) {
      const status = api.getTrackingDataReceptionStatus();
      printTrackingDataReceptionStatusIfChanged(api, log, previousStatus, status);
      previousStatus = status;

      if (await api.waitForNewTrackingStateSet(0)) {
        printLatestTrackingStateSet(log, api.getLastTrackingStateSet());
      }

      printSimGameCameraState(api, log, api.sampleSmoothSimGameCameraState());
      await delay(100);
    }
  } finally {
    api.destroy();
  }
}

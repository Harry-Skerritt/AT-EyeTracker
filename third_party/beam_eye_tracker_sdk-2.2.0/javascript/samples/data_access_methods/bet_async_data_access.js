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

export async function runAsyncDataAccessSample(log, shouldStop) {
  const api = await createSession("Async JavaScript Sample");
  let previousStatus = api.getTrackingDataReceptionStatus();

  log.write("Running async data access sample.");
  printTrackingDataReceptionStatus(api, log, previousStatus);

  api.startReceivingTrackingData({
    onStatusChanged(status) {
      printTrackingDataReceptionStatusIfChanged(api, log, previousStatus, status);
      previousStatus = status;
    },
    onTrackingStateSetUpdate(trackingStateSet) {
      printLatestTrackingStateSet(log, trackingStateSet);
    },
  });

  try {
    const endTimeMs = performance.now() + 30_000;
    while (!shouldStop() && performance.now() < endTimeMs) {
      printSimGameCameraState(api, log, api.sampleSmoothSimGameCameraState());
      await delay(16);
    }
  } finally {
    api.destroy();
  }
}

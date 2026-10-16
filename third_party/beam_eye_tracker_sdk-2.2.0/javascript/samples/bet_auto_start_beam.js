/**
 * Copyright (c) 2026, Eyeware Tech SA.
 *
 * All rights reserved.
 */
import {
  Status,
  createSession,
  delay,
  printTrackingDataReceptionStatus,
  printTrackingDataReceptionStatusIfChanged,
} from "./beam_sample_utils.js";

export async function runAutoStartBeamSample(log, shouldStop) {
  const api = await createSession("Auto Start Beam JavaScript Sample");
  let previousStatus = api.getTrackingDataReceptionStatus();

  log.write("Running auto-start sample.");
  printTrackingDataReceptionStatus(api, log, previousStatus);
  api.attemptStartingTheBeamEyeTracker();

  try {
    let count = 0;
    while (!shouldStop() && count < 400) {
      const status = api.getTrackingDataReceptionStatus();
      printTrackingDataReceptionStatusIfChanged(api, log, previousStatus, status);

      if (previousStatus === Status.ATTEMPTING_TRACKING_AUTO_START && status !== previousStatus) {
        break;
      }

      previousStatus = status;
      count += 1;
      await delay(100);
    }
  } finally {
    api.destroy();
  }
}

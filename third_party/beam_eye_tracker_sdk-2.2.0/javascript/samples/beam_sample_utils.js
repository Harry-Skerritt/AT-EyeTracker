/**
 * Copyright (c) 2026, Eyeware Tech SA.
 *
 * All rights reserved.
 */
import { Status } from "../index.js";

export { Status, createSession } from "../index.js";

export function createSampleLog(element) {
  return {
    clear() {
      element.textContent = "";
    },
    write(message) {
      element.textContent += `${message}\n`;
      element.scrollTop = element.scrollHeight;
    },
  };
}

export function printTrackingDataReceptionStatus(api, log, status) {
  log.write("****************************************************");
  log.write(statusMessage(api, status));
  log.write("****************************************************");
}

export function printTrackingDataReceptionStatusIfChanged(api, log, previousStatus, status) {
  if (previousStatus === status) {
    return;
  }
  log.write("****************************************************");
  if (
    previousStatus === Status.ATTEMPTING_TRACKING_AUTO_START &&
    status === Status.RECEIVING_TRACKING_DATA
  ) {
    log.write("Successfully auto started the Beam Eye Tracker");
  } else if (
    previousStatus === Status.ATTEMPTING_TRACKING_AUTO_START &&
    status === Status.NOT_RECEIVING_TRACKING_DATA
  ) {
    log.write("Failed to auto start the Beam Eye Tracker");
  } else {
    log.write(statusMessage(api, status));
  }
  log.write("****************************************************");
}

export function printLatestTrackingStateSet(log, trackingStateSet) {
  if (!trackingStateSet.valid) {
    log.write("Not receiving data from the Beam Eye Tracker.");
    return;
  }

  const userState = trackingStateSet.user_state;
  if (!userState?.valid) {
    log.write("UserState data is not valid and should be ignored.");
    return;
  }

  const headPose = userState.head_pose;
  const gaze = userState.unified_screen_gaze;
  const headTranslation = headPose.translation_from_hcs_to_wcs;
  const parts = [];

  if (headPose.confidence === 0) {
    parts.push("Tracking is active but the user is not being tracked.");
  } else {
    parts.push(
      `Head pose: X = ${formatNumber(headTranslation.x)}, ` +
        `Y = ${formatNumber(headTranslation.y)}, Z = ${formatNumber(headTranslation.z)}`,
    );
  }

  if (gaze.confidence === 0) {
    parts.push("User is not looking at the screen.");
  } else {
    parts.push(`Point of regard: (${gaze.point_of_regard.x}, ${gaze.point_of_regard.y})`);
  }

  log.write(parts.join(" "));
}

export function printSimGameCameraState(api, log, cameraState) {
  if (!cameraState.valid) {
    return;
  }
  const t = api.computeSmoothSimGameCameraTransformParameters(cameraState);
  log.write(
    `SimGameCameraState: yaw=${formatNumber(t.yaw_in_radians)} ` +
      `pitch=${formatNumber(t.pitch_in_radians)} roll=${formatNumber(t.roll_in_radians)} ` +
      `x=${formatNumber(t.x_in_meters)} y=${formatNumber(t.y_in_meters)} ` +
      `z=${formatNumber(t.z_in_meters)}`,
  );
}

export function delay(ms) {
  return new Promise((resolve) => {
    setTimeout(resolve, ms);
  });
}

function statusMessage(api, status) {
  switch (status) {
    case Status.RECEIVING_TRACKING_DATA:
      return "Receiving tracking data.";
    case Status.ATTEMPTING_TRACKING_AUTO_START:
      return "Attempting to auto start tracking.";
    case Status.NOT_RECEIVING_TRACKING_DATA:
    default:
      return "Not receiving tracking data.";
  }
}

function formatNumber(value) {
  if (!Number.isFinite(value)) {
    return "n/a";
  }
  return value.toFixed(4);
}

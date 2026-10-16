/**
 * Copyright (c) 2026, Eyeware Tech SA.
 *
 * All rights reserved.
 */
import { Status, createSession } from "../../index.js";

const SKETCHFAB_MODEL_UID = "eedd81058f5343648d328d171722b6b9";
// Global cockpit eye offset in Beam camera coordinates. It is applied to both
// the zero-pose camera and live Beam API poses before Sketchfab basis conversion.
const GLOBAL_COCKPIT_EYE_POSITION_OFFSET_IN_METERS = {
  xLeft: 0.05,
  yUp: 0.4,
  zForward: -0.5,
};
const COCKPIT_CAMERA_POSITION_LIMITS_IN_METERS = {
  xLeft: { min: -0.5, max: 0.5 },
  yUp: { min: 0.0, max: 0.5 },
  zForward: { min: -0.595, max: 0.0 },
};
const SKETCHFAB_COCKPIT_MODEL_UNITS_PER_METER = 140.0;
const COCKPIT_LOOK_TARGET_DISTANCE_IN_METERS = 1.0;
const SKETCHFAB_CAMERA_UPDATE_DURATION_SECONDS = 0;

const statusElement = document.querySelector("#status");
const autoStartButton = document.querySelector("#auto-start");
const recenterButton = document.querySelector("#recenter");
const eyeTrackingToggle = document.querySelector("#use-eye-tracking");
const headTrackingToggle = document.querySelector("#use-head-tracking");
const errorElement = document.querySelector("#error");
const frameElement = document.querySelector("#api-frame");

let sketchfabApi = null;
let api = null;
let cameraTimer = 0;
let statusTimer = 0;
let recentering = false;
let cockpitCameraOriginPosition = null;
let zeroPoseCockpitCameraPosition = null;
let sketchfabForward = [0, 0, -1];
let sketchfabRight = [1, 0, 0];
let sketchfabUp = [0, 1, 0];
let sketchfabLookTargetDistance = 1.0;

function sub(a, b) {
  return [a[0] - b[0], a[1] - b[1], a[2] - b[2]];
}

function add(a, b) {
  return [a[0] + b[0], a[1] + b[1], a[2] + b[2]];
}

function scale(a, s) {
  return [a[0] * s, a[1] * s, a[2] * s];
}

function vlen(a) {
  return Math.sqrt(a[0] * a[0] + a[1] * a[1] + a[2] * a[2]);
}

function norm(a) {
  const length = vlen(a) || 1;
  return [a[0] / length, a[1] / length, a[2] / length];
}

function cross(a, b) {
  return [
    a[1] * b[2] - a[2] * b[1],
    a[2] * b[0] - a[0] * b[2],
    a[0] * b[1] - a[1] * b[0],
  ];
}

function clampToLimit(value, limit) {
  const min = limit.min ?? -Infinity;
  const max = limit.max ?? Infinity;
  return Math.min(Math.max(value, min), max);
}

function convertBeamVectorToSketchfabVector(xLeft, yUp, zForward) {
  // Beam expresses camera-local vectors in axes [left, up, forward]. The
  // neutral Sketchfab camera basis is captured from the model's initial camera.
  // Converting a Beam vector is therefore a change of basis:
  // v_sketchfab = -x_beam*sketchfabRight + y_beam*sketchfabUp + z_beam*sketchfabForward.
  // The minus sign is the Sketchfab-specific lateral sign correction.
  return add(
    add(scale(sketchfabRight, -xLeft), scale(sketchfabUp, yUp)),
    scale(sketchfabForward, zForward),
  );
}

function convertBeamPositionOffsetMetersToSketchfabVector(xLeft, yUp, zForward) {
  return convertBeamVectorToSketchfabVector(
    xLeft * SKETCHFAB_COCKPIT_MODEL_UNITS_PER_METER,
    yUp * SKETCHFAB_COCKPIT_MODEL_UNITS_PER_METER,
    zForward * SKETCHFAB_COCKPIT_MODEL_UNITS_PER_METER,
  );
}

function clampCockpitCameraPositionMeters(position) {
  return {
    xLeft: clampToLimit(position.xLeft, COCKPIT_CAMERA_POSITION_LIMITS_IN_METERS.xLeft),
    yUp: clampToLimit(position.yUp, COCKPIT_CAMERA_POSITION_LIMITS_IN_METERS.yUp),
    zForward: clampToLimit(position.zForward, COCKPIT_CAMERA_POSITION_LIMITS_IN_METERS.zForward),
  };
}

function calculateCockpitCameraPosition(xLeft, yUp, zForward) {
  const clampedPosition = clampCockpitCameraPositionMeters({
    xLeft: GLOBAL_COCKPIT_EYE_POSITION_OFFSET_IN_METERS.xLeft + xLeft,
    yUp: GLOBAL_COCKPIT_EYE_POSITION_OFFSET_IN_METERS.yUp + yUp,
    zForward: GLOBAL_COCKPIT_EYE_POSITION_OFFSET_IN_METERS.zForward + zForward,
  });
  return add(
    cockpitCameraOriginPosition,
    convertBeamPositionOffsetMetersToSketchfabVector(
      clampedPosition.xLeft,
      clampedPosition.yUp,
      clampedPosition.zForward,
    ),
  );
}

function calculateSketchfabLookDirection(transform) {
  const roll = transform.roll_in_radians;
  const pitch = transform.pitch_in_radians;
  const yaw = transform.yaw_in_radians;

  const cr = Math.cos(roll);
  const sr = Math.sin(roll);
  const cp = Math.cos(pitch);
  const sp = Math.sin(pitch);
  const cy = Math.cos(yaw);
  const sy = Math.sin(yaw);

  // Beam SDK camera rotations use the intrinsic z-y'-x'' convention:
  // R = Rz(roll) * Ry(yaw) * Rx(pitch). Sketchfab setCameraLookAt needs a
  // look direction rather than yaw/pitch/roll, so we rotate Beam's local
  // forward axis [0, 0, 1] by R. That is the third column of the matrix R:
  // [cr*sy*cp + sr*sp, sr*sy*cp - cr*sp, cy*cp].
  // Sketchfab cannot apply roll around the final look direction with this API,
  // but roll still contributes to the look direction when combined with yaw or pitch.
  const beamForwardXAxis = cr * sy * cp + sr * sp;
  const beamForwardYAxis = sr * sy * cp - cr * sp;
  const beamForwardZAxis = cy * cp;
  return norm(
    convertBeamVectorToSketchfabVector(beamForwardXAxis, beamForwardYAxis, beamForwardZAxis),
  );
}

function setStatus(message) {
  statusElement.textContent = message;
}

function initializeSketchfab() {
  const SketchfabViewer = globalThis.Sketchfab;
  if (typeof SketchfabViewer === "undefined") {
    throw new Error("Sketchfab Viewer API did not load.");
  }

  const client = new SketchfabViewer("1.12.1", frameElement);
  client.init(SKETCHFAB_MODEL_UID, {
    success(apiObj) {
      sketchfabApi = apiObj;
      sketchfabApi.start();
      sketchfabApi.addEventListener("viewerready", () => {
        sketchfabApi.setCameraEasing("easeLinear");
        sketchfabApi.setUserInteraction(false);
        initializeNeutralCamera();
      });
    },
    error() {
      errorElement.style.display = "flex";
    },
    autostart: 1,
    ui_infos: 0,
    ui_controls: 0,
    ui_stop: 0,
    ui_watermark: 0,
    ui_watermark_link: 0,
    ui_help: 0,
    ui_settings: 0,
    ui_inspector: 0,
    ui_annotations: 0,
    ui_vr: 0,
    ui_ar: 0,
    ui_ar_help: 0,
    ui_fullscreen: 0,
    ui_hint: 0,
    ui_loading: 0,
    ui_color: "16131F",
    dnt: 1,
    scrollwheel: 0,
  });
}

function initializeNeutralCamera() {
  sketchfabApi.getCameraLookAt((err, camera) => {
    if (err) {
      return;
    }

    sketchfabLookTargetDistance =
      COCKPIT_LOOK_TARGET_DISTANCE_IN_METERS * SKETCHFAB_COCKPIT_MODEL_UNITS_PER_METER;
    const forward = sub(camera.position, camera.target);
    // Sketchfab model axes are model-dependent, so use the initial camera as the
    // neutral cockpit basis that Beam's local camera transform is applied onto.
    sketchfabForward = norm(forward);
    sketchfabRight = norm(cross(sketchfabForward, [0, 1, 0]));
    sketchfabUp = norm(cross(sketchfabRight, sketchfabForward));
    cockpitCameraOriginPosition = camera.target;
    zeroPoseCockpitCameraPosition = calculateCockpitCameraPosition(0, 0, 0);
  });
}

async function initializeBeam() {
  api = await createSession("Sketchfab Cockpit JavaScript Sample");
  autoStartButton.disabled = false;
  recenterButton.disabled = false;
  setStatusForBeamState();

  statusTimer = window.setInterval(setStatusForBeamState, 250);
  // Sketchfab's public Viewer API does not expose a documented pre-render camera callback.
  cameraTimer = window.setInterval(updateCameraFromBeam, 1000 / 120);
}

function setStatusForBeamState() {
  if (!api) {
    setStatus("Loading Beam SDK...");
    return;
  }

  const status = api.getTrackingDataReceptionStatus();
  if (status === Status.RECEIVING_TRACKING_DATA) {
    setStatus(
      zeroPoseCockpitCameraPosition ? "Receiving Beam camera data." : "Loading cockpit model...",
    );
  } else if (status === Status.ATTEMPTING_TRACKING_AUTO_START) {
    setStatus("Starting tracker...");
  } else {
    setStatus("Not receiving Beam camera data.");
  }
}

function updateCameraFromBeam() {
  if (!api) {
    return;
  }

  const status = api.getTrackingDataReceptionStatus();
  if (status !== Status.RECEIVING_TRACKING_DATA) {
    return;
  }

  const cameraState = api.sampleSmoothSimGameCameraState();
  if (!cameraState.valid) {
    return;
  }

  const transform = api.computeSmoothSimGameCameraTransformParameters(
    cameraState,
    eyeTrackingToggle.checked ? 1.0 : 0.0,
    headTrackingToggle.checked ? 1.0 : 0.0,
  );

  applyCameraTransform(transform);
}

function applyCameraTransform(transform) {
  if (!sketchfabApi || !zeroPoseCockpitCameraPosition) {
    return;
  }

  const lookDirection = calculateSketchfabLookDirection(transform);
  const eye = calculateCockpitCameraPosition(
    transform.x_in_meters,
    transform.y_in_meters,
    transform.z_in_meters,
  );
  const target = add(eye, scale(lookDirection, sketchfabLookTargetDistance));
  sketchfabApi.setCameraLookAt(eye, target, SKETCHFAB_CAMERA_UPDATE_DURATION_SECONDS);
}

autoStartButton.addEventListener("click", () => {
  api?.attemptStartingTheBeamEyeTracker();
});

function startRecentering(event) {
  event.preventDefault();
  recenterButton.setPointerCapture?.(event.pointerId);
  recentering = Boolean(api?.startRecenterSimGameCamera());
}

function stopRecentering(event) {
  event.preventDefault();
  if (recentering) {
    api?.stopRecenterSimGameCamera();
    recentering = false;
  }
  recenterButton.releasePointerCapture?.(event.pointerId);
}

recenterButton.addEventListener("pointerdown", startRecentering);
recenterButton.addEventListener("pointerup", stopRecentering);
recenterButton.addEventListener("pointercancel", stopRecentering);
recenterButton.addEventListener("lostpointercapture", () => {
  if (recentering) {
    api?.stopRecenterSimGameCamera();
    recentering = false;
  }
});

window.addEventListener("beforeunload", () => {
  if (cameraTimer) {
    window.clearInterval(cameraTimer);
  }
  if (statusTimer) {
    window.clearInterval(statusTimer);
  }
  if (recentering) {
    api?.stopRecenterSimGameCamera();
  }
  api?.destroy();
});

try {
  initializeSketchfab();
  await initializeBeam();
} catch (error) {
  const message = error instanceof Error ? error.message : String(error);
  if (message.includes("beam_eye_tracker_client.js")) {
    setStatus("Beam SDK runtime not found. Build or install the wasm package before serving this sample.");
  } else {
    setStatus(message);
  }
}

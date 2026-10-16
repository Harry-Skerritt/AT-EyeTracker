/**
 * Copyright (c) 2026, Eyeware Tech SA.
 *
 * All rights reserved.
 */
import createBeamEyeTrackerModule from "./lib/beam_eye_tracker_client.js";

export const Status = Object.freeze({
  NOT_RECEIVING_TRACKING_DATA: 0,
  RECEIVING_TRACKING_DATA: 1,
  ATTEMPTING_TRACKING_AUTO_START: 2,
});

let modulePromise = null;

export async function loadBeamEyeTrackerModule() {
  if (!modulePromise) {
    modulePromise = createBeamEyeTrackerModule();
  }
  return modulePromise;
}

export async function createSession(friendlyName, viewportGeometry = {}) {
  const module = await loadBeamEyeTrackerModule();
  return new BeamEyeTrackerSession(module, friendlyName, viewportGeometry);
}

export class BeamEyeTrackerSession {
  constructor(module, friendlyName, viewportGeometry = {}) {
    this.module = module;
    const point00 = viewportGeometry.point00 ?? { x: 0, y: 0 };
    const point11 = viewportGeometry.point11 ?? { x: 0, y: 0 };

    this.handle = module.ccall(
      "BET_JS_CreateSession",
      "number",
      ["string", "number", "number", "number", "number"],
      [friendlyName, point00.x, point00.y, point11.x, point11.y],
    );
    if (!this.handle) {
      throw new Error("Could not create Beam Eye Tracker API instance.");
    }

    this._createWrappers();
  }

  _createWrappers() {
    const m = this.module;
    this._destroy = m.cwrap("BET_JS_DestroySession", null, ["number"]);
    this._getStatus = m.cwrap("BET_JS_GetTrackingDataReceptionStatus", "number", ["number"]);
    this._statusName = m.cwrap("BET_JS_GetTrackingDataReceptionStatusName", "string", ["number"]);
    this._attemptAutoStart = m.cwrap("BET_JS_AttemptStartingTheBeamEyeTracker", null, ["number"]);
    this._recenterCameraStart = m.cwrap("BET_JS_RecenterSimGameCameraStart", "number", ["number"]);
    this._recenterCameraEnd = m.cwrap("BET_JS_RecenterSimGameCameraEnd", null, ["number"]);
    this._waitForNewTrackingStateSet = m.cwrap("BET_JS_WaitForNewTrackingStateSet", "number", [
      "number",
      "number",
    ]);
    this._lastTrackingStateSetJson = m.cwrap("BET_JS_GetLastTrackingStateSetJson", "string", ["number"]);
    this._sampleSmoothCameraJson = m.cwrap(
      "BET_JS_SampleSmoothSimGameCameraStateJson",
      "string",
      ["number"],
    );
    this._computeCameraTransformJson = m.cwrap(
      "BET_JS_ComputeSimGameCameraTransformParametersJson",
      "string",
      [
        "number",
        "number",
        "number",
        "number",
        "number",
        "number",
        "number",
        "number",
        "number",
        "number",
        "number",
        "number",
        "number",
        "number",
        "number",
        "number",
      ],
    );
    this._startReceiving = m.cwrap("BET_JS_StartReceivingTrackingData", "number", [
      "number",
      "number",
      "number",
      "number",
    ]);
    this._stopReceiving = m.cwrap("BET_JS_StopReceivingTrackingData", null, ["number"]);
  }

  destroy() {
    this.stopReceivingTrackingData();
    if (this.handle) {
      this._destroy(this.handle);
      this.handle = 0;
    }
  }

  getTrackingDataReceptionStatus() {
    return this._getStatus(this.handle);
  }

  getTrackingDataReceptionStatusName(status = this.getTrackingDataReceptionStatus()) {
    return this._statusName(status);
  }

  attemptStartingTheBeamEyeTracker() {
    this._attemptAutoStart(this.handle);
  }

  startRecenterSimGameCamera() {
    return Boolean(this._recenterCameraStart(this.handle));
  }

  stopRecenterSimGameCamera() {
    this._recenterCameraEnd(this.handle);
  }

  async waitForNewTrackingStateSet(timeoutMs = 1000, pollIntervalMs = 16) {
    const timeout = Math.max(0, Number(timeoutMs) || 0);
    const interval = Math.max(0, Number(pollIntervalMs) || 0);
    const deadline = performance.now() + timeout;

    do {
      if (this._checkForNewTrackingStateSet()) {
        return true;
      }

      if (performance.now() >= deadline) {
        return false;
      }

      await delay(Math.min(interval, Math.max(0, deadline - performance.now())));
    } while (this.handle);

    return false;
  }

  _checkForNewTrackingStateSet() {
    return Boolean(this._waitForNewTrackingStateSet(this.handle, 0));
  }

  getLastTrackingStateSet() {
    return JSON.parse(this._lastTrackingStateSetJson(this.handle));
  }

  sampleSmoothSimGameCameraState() {
    return JSON.parse(this._sampleSmoothCameraJson(this.handle));
  }

  computeSmoothSimGameCameraTransformParameters(
    cameraState,
    eyeTrackingWeight = 1.0,
    headTrackingWeight = 1.0,
  ) {
    if (
      !cameraState?.valid ||
      !cameraState.eye_tracking_pose_component ||
      !cameraState.head_tracking_pose_component
    ) {
      throw new TypeError("A valid SimGameCameraState is required.");
    }

    const eye = cameraState.eye_tracking_pose_component;
    const head = cameraState.head_tracking_pose_component;
    return JSON.parse(
      this._computeCameraTransformJson(
        this.handle,
        cameraState.timestamp_in_seconds ?? -1,
        eye.roll_in_radians,
        eye.pitch_in_radians,
        eye.yaw_in_radians,
        eye.x_in_meters,
        eye.y_in_meters,
        eye.z_in_meters,
        head.roll_in_radians,
        head.pitch_in_radians,
        head.yaw_in_radians,
        head.x_in_meters,
        head.y_in_meters,
        head.z_in_meters,
        eyeTrackingWeight,
        headTrackingWeight,
      ),
    );
  }

  startReceivingTrackingData({ onStatusChanged, onTrackingStateSetUpdate }) {
    this.stopReceivingTrackingData();

    this._lastStatus = this.getTrackingDataReceptionStatus();
    this._receiveTimer = setInterval(() => {
      if (!this.handle) {
        return;
      }

      const status = this.getTrackingDataReceptionStatus();
      if (status !== this._lastStatus) {
        this._lastStatus = status;
        onStatusChanged?.(status);
      }

      if (this._checkForNewTrackingStateSet()) {
        onTrackingStateSetUpdate?.(this.getLastTrackingStateSet());
      }
    }, 100);
  }

  stopReceivingTrackingData() {
    if (this._receiveTimer) {
      clearInterval(this._receiveTimer);
      this._receiveTimer = 0;
    }
    if (this.handle && this._statusCallback) {
      this._stopReceiving(this.handle);
    }
    if (this._statusCallback) {
      this.module.removeFunction(this._statusCallback);
      this._statusCallback = 0;
    }
    if (this._trackingCallback) {
      this.module.removeFunction(this._trackingCallback);
      this._trackingCallback = 0;
    }
  }
}

function delay(ms) {
  return new Promise((resolve) => {
    setTimeout(resolve, ms);
  });
}

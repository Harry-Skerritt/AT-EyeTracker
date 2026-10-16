/**
 * Copyright (c) 2026, Eyeware Tech SA.
 *
 * All rights reserved.
 */
import { createSampleLog } from "./beam_sample_utils.js";
import { runAutoStartBeamSample } from "./bet_auto_start_beam.js";
import { runAsyncDataAccessSample } from "./data_access_methods/bet_async_data_access.js";
import { runPollingDataAccessSample } from "./data_access_methods/bet_polling_data_access.js";
import { runSyncDataAccessSample } from "./data_access_methods/bet_sync_data_access.js";

const samples = new Map([
  ["sync", runSyncDataAccessSample],
  ["polling", runPollingDataAccessSample],
  ["async", runAsyncDataAccessSample],
  ["auto-start", runAutoStartBeamSample],
]);

const sampleSelect = document.querySelector("#sample");
const runButton = document.querySelector("#run");
const stopButton = document.querySelector("#stop");
const clearButton = document.querySelector("#clear");
const log = createSampleLog(document.querySelector("#log"));

let stopRequested = false;
let running = false;

runButton.addEventListener("click", async () => {
  if (running) {
    return;
  }

  const sample = samples.get(sampleSelect.value);
  if (!sample) {
    return;
  }

  running = true;
  stopRequested = false;
  runButton.disabled = true;
  stopButton.disabled = false;
  sampleSelect.disabled = true;
  log.clear();

  try {
    await sample(log, () => stopRequested);
  } catch (error) {
    log.write(error instanceof Error ? error.stack || error.message : String(error));
  } finally {
    running = false;
    runButton.disabled = false;
    stopButton.disabled = true;
    sampleSelect.disabled = false;
  }
});

stopButton.addEventListener("click", () => {
  stopRequested = true;
});

clearButton.addEventListener("click", () => {
  log.clear();
});

const urlParams = new URLSearchParams(window.location.search);
const initialSample = urlParams.get("sample");
if (initialSample && samples.has(initialSample)) {
  sampleSelect.value = initialSample;
}
if (urlParams.get("autorun") === "1") {
  window.setTimeout(() => {
    runButton.click();
  }, 0);
}

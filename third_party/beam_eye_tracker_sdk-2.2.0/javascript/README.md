# Beam Eye Tracker JavaScript SDK (Beta)

This beta package provides the Beam Eye Tracker SDK client for JavaScript applications. It exposes
an ES module API backed by a WebAssembly runtime and can be used from browsers, Electron renderer
processes, Electron main processes, and Node.js.

Import the package entry point:

```js
import { createSession } from "@eyeware/beam-eye-tracker";

const api = await createSession("My JavaScript Client");
console.log(api.getTrackingDataReceptionStatusName());
api.destroy();
```

The package includes:

- `index.js`: public JavaScript API
- `index.d.ts`: TypeScript declarations
- `lib/beam_eye_tracker_client.js`: Emscripten runtime glue
- `lib/beam_eye_tracker_client.wasm`: WebAssembly module

Keep the `lib` directory next to `index.js` when copying or publishing the package. The generated
JavaScript glue loads the wasm module using that relative layout.

This package uses Emscripten pthreads. Browser-based hosts must serve the application and SDK files
with cross-origin isolation headers so `SharedArrayBuffer` is available:

- `Cross-Origin-Opener-Policy: same-origin`
- `Cross-Origin-Embedder-Policy: require-corp`

For latency-critical desktop integrations, prefer the native C, C++, C#, or Python SDK clients for
the target platform. The JavaScript package is most appropriate when your application is already
JavaScript-based or WebAssembly deployment is required.

The SDK archive also includes browser samples. From this directory, run:

```sh
python3 serve_samples.py
```

Then open `http://127.0.0.1:8765/samples/`.

The Sketchfab cockpit sample is available at `http://127.0.0.1:8765/samples/cockpit_view/`.

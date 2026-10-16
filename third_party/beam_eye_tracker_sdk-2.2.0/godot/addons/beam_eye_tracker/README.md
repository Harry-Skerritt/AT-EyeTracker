# Beam Eye Tracker Plugin for Godot

This beta plugin provides Godot C# access to the Beam Eye Tracker SDK.

## Package Contents

- `BeamEyeTracker.cs`: C# wrapper around the Beam SDK native client.
- `BeamEyeTrackerInputDevice.cs`: Godot node that polls tracking data and emits Godot signals.
- `BeamEyeTrackerControls.cs`: input action helper.
- `FollowHeadPoseBehaviour.cs`: example behaviour for applying head pose to a node.
- `bin/x86_64/beam_eye_tracker_client.dll`: Windows native SDK client library.

The beta plugin included in the SDK archive is Windows-only.

## Requirements

- Godot 4.0 or later with C# support.
- Windows 10 or newer.
- Beam Eye Tracker application installed and configured.
- Webcam or smartphone tracking source configured in Beam Eye Tracker.

## Installation

1. Copy `godot/addons/beam_eye_tracker` from the SDK archive to your Godot project's `addons/` directory.
2. Enable the plugin in `Project > Project Settings > Plugins`.
3. Add a `BeamEyeTrackerInputDevice` node to the scene that needs tracking data.

## Tracking Data

`BeamEyeTrackerInputDevice` exposes:

- tracking status changes;
- head pose;
- unified-screen and viewport gaze;
- sim game camera position and rotation;
- foveated rendering state.

The node samples the smoothed sim game camera state once per Godot frame. Camera
rotation preserves the SDK 2.2 sim game camera convention and is exposed as a
Godot `Basis` for direct camera control.
`IsCameraPoseValid` and `CameraPoseValidityChanged` distinguish tracking reception
from availability of a valid smoothed camera pose. The bundled
`CameraControlBehaviour.cs` resets its controlled camera pose to identity once
when a previously valid camera pose becomes invalid. A developer can decide
whether to apply this reset or return controls to mouse and keyboard in a custom
behaviour.

## Quick Start

```csharp
using Godot;

public partial class BeamConsumer : Node
{
    public override void _Ready()
    {
        var beam = GetNode<BeamEyeTrackerInputDevice>("BeamEyeTrackerInputDevice");
        beam.TrackingStatusChanged += isTracking => GD.Print($"Beam tracking: {isTracking}");
        beam.CameraPoseValidityChanged += isValid =>
            GD.Print($"Beam camera pose valid: {isValid}");
        beam.CameraStateUpdated += (position, rotation) =>
            GD.Print($"Camera position={position}, rotation={rotation}");
    }
}
```

## Documentation

Full SDK documentation is available at https://docs.beam.eyeware.tech/

## License

This plugin is licensed under the same terms as the Beam Eye Tracker SDK.

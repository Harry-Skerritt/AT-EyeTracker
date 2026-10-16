using System;
using System.Collections.Generic;
using Eyeware.BeamEyeTracker;
using Godot;

public partial class BeamEyeTrackerInputDevice : Node
{
    // Signals using Godot-compatible types
    [Signal]
    public delegate void HeadPoseUpdatedEventHandler(
        Transform3D headTransform,
        int confidence,
        ulong trackSessionUid
    );

    [Signal]
    public delegate void GazeUpdatedEventHandler(
        Vector2 unifiedScreenGaze,
        Vector2 viewportGaze,
        int unifiedScreenConfidence,
        int viewportConfidence,
        double timestamp
    );

    [Signal]
    public delegate void CameraStateUpdatedEventHandler(
        Vector3 position,
        Basis rotation
    );

    [Signal]
    public delegate void CameraPoseValidityChangedEventHandler(bool isValid);

    [Signal]
    public delegate void FoveatedRenderingUpdatedEventHandler(
        Vector2 center,
        float radiusLevel1,
        float radiusLevel2,
        float radiusLevel3,
        float radiusLevel4,
        double timestamp
    );

    [Signal]
    public delegate void TrackingStatusChangedEventHandler(bool isTracking);

    // Public properties using Godot-compatible types
    public bool IsTracking { get; private set; } = false;

    // Head pose data
    public Transform3D HeadTransform { get; private set; } = Transform3D.Identity;
    public int HeadPoseConfidence { get; private set; } = 0;
    public ulong HeadTrackSessionUid { get; private set; } = 0;

    // Gaze data
    public Vector2 UnifiedScreenGaze { get; private set; } = Vector2.Zero;
    public Vector2 ViewportGaze { get; private set; } = Vector2.Zero;
    public int UnifiedScreenConfidence { get; private set; } = 0;
    public int ViewportConfidence { get; private set; } = 0;
    public double GazeTimestamp { get; private set; } = 0.0;

    // Camera data
    public Vector3 CameraPosition { get; private set; } = Vector3.Zero;
    public Basis CameraRotation { get; private set; } = Basis.Identity;
    public bool IsCameraPoseValid { get; private set; } = false;

    // Foveated rendering data
    public Vector2 FoveatedCenter { get; private set; } = Vector2.Zero;
    public float FoveatedRadiusLevel1 { get; private set; } = 0.0f;
    public float FoveatedRadiusLevel2 { get; private set; } = 0.0f;
    public float FoveatedRadiusLevel3 { get; private set; } = 0.0f;
    public float FoveatedRadiusLevel4 { get; private set; } = 0.0f;
    public double FoveatedTimestamp { get; private set; } = 0.0;

    // Private fields for internal API usage
    private bool _isInitialized = false;
#nullable enable
    private API? _api;
#nullable disable
    private double _lastReceivedTimestamp = Constants.NullDataTimestamp;

    // Internal storage of original types
    private HeadPose _currentHeadPose;
    private UserState _currentUserState;
    private SimGameCameraState _currentCameraState;
    private FoveatedRenderingState _currentFoveatedState;

    public override void _Ready()
    {
        _initialize_api();
    }

    private void _initialize_api()
    {
        try
        {
            // Create viewport geometry for the game window
            var viewportGeometry = new ViewportGeometry(
                new Point(0, 0),
                new Point(DisplayServer.WindowGetSize().X, DisplayServer.WindowGetSize().Y)
            );

            // Initialize the C# API with the application name and viewport geometry
            _api = new API("Godot Beam Eye Tracker", viewportGeometry);
            _isInitialized = true;
            GD.Print("Beam Eye Tracker API initialized successfully");
        }
        catch (Exception e)
        {
            GD.PrintErr($"Failed to initialize Beam Eye Tracker API: {e.Message}");
            _isInitialized = false;
        }
    }

    public override void _Process(double delta)
    {
        if (!_isInitialized || _api == null)
            return;

        try
        {
            _update_tracking_data();
        }
        catch (Exception e)
        {
            GD.PrintErr($"Error updating tracking data: {e.Message}");
        }
    }

    private void _update_tracking_data()
    {
        if (_api == null)
            return;

        // Check tracking data reception status
        var currentDataReceptionStatus = _api.GetTrackingDataReceptionStatus();
        bool newTrackingStatus =
            currentDataReceptionStatus == TrackingDataReceptionStatus.ReceivingTrackingData;

        if (newTrackingStatus != IsTracking)
        {
            IsTracking = newTrackingStatus;
            EmitSignal(SignalName.TrackingStatusChanged, IsTracking);
        }

        // Sample the smoothed sim game camera state once per _Process call (i.e. per Godot
        // frame), regardless of whether a new TrackingStateSet has arrived. This decouples
        // the in-game camera signal from the tracking rate and aligns it with the render rate,
        // which is the recommended pattern for game-engine integrations.
        SimGameCameraState smoothedCameraState = _api.SampleSmoothSimGameCameraState();
        if (smoothedCameraState.TimestampInSeconds == Constants.NullDataTimestamp)
        {
            _set_camera_pose_validity(false);
        }
        else
        {
            _set_camera_pose_validity(true);
            _currentCameraState = smoothedCameraState;
            _update_camera_data(smoothedCameraState);
            EmitSignal(
                SignalName.CameraStateUpdated,
                CameraPosition,
                CameraRotation
            );
        }

        // Poll for new tracking data without blocking. Used for head pose, gaze, and foveated
        // rendering signals consumed at the tracking rate. The sim game camera state has its
        // own path above.
        if (_api.WaitForNewTrackingData(ref _lastReceivedTimestamp, 0))
        {
            var trackingStateSet = _api.GetLatestTrackingStateSet();

            // Update head pose
            var headPose = trackingStateSet.UserState.HeadPose;
            if (headPose.Confidence != TrackingConfidence.LostTracking)
            {
                _currentHeadPose = headPose;
                _update_head_pose_data(headPose);
                EmitSignal(
                    SignalName.HeadPoseUpdated,
                    HeadTransform,
                    HeadPoseConfidence,
                    HeadTrackSessionUid
                );
            }

            // Update user state (includes gaze data)
            var userState = trackingStateSet.UserState;
            if (userState.TimestampInSeconds != Constants.NullDataTimestamp)
            {
                _currentUserState = userState;
                _update_gaze_data(userState);
                EmitSignal(
                    SignalName.GazeUpdated,
                    UnifiedScreenGaze,
                    ViewportGaze,
                    UnifiedScreenConfidence,
                    ViewportConfidence,
                    GazeTimestamp
                );
            }

            // Update foveated rendering state
            var foveatedState = trackingStateSet.FoveatedRenderingState;
            if (foveatedState.TimestampInSeconds != Constants.NullDataTimestamp)
            {
                _currentFoveatedState = foveatedState;
                _update_foveated_data(foveatedState);
                EmitSignal(
                    SignalName.FoveatedRenderingUpdated,
                    FoveatedCenter,
                    FoveatedRadiusLevel1,
                    FoveatedRadiusLevel2,
                    FoveatedRadiusLevel3,
                    FoveatedRadiusLevel4,
                    FoveatedTimestamp
                );
            }
        }
    }

    private void _set_camera_pose_validity(bool isValid)
    {
        if (IsCameraPoseValid == isValid)
            return;

        IsCameraPoseValid = isValid;
        EmitSignal(SignalName.CameraPoseValidityChanged, IsCameraPoseValid);
    }

    private void _update_head_pose_data(HeadPose headPose)
    {
        // Convert to Godot Vector3 for position
        Vector3 position = new Vector3(
            headPose.TranslationFromHcsToWcs.X,
            headPose.TranslationFromHcsToWcs.Y,
            headPose.TranslationFromHcsToWcs.Z
        );

        // Assuming row-major order:
        // [ m00, m01, m02,  // Row 0
        //   m10, m11, m12,  // Row 1
        //   m20, m21, m22 ] // Row 2
        // Convert to Basis (column-major, so we transpose by assigning rows to columns)
        Vector3 col0 = new Vector3(
            headPose.RotationFromHcsToWcs[0],
            headPose.RotationFromHcsToWcs[3],
            headPose.RotationFromHcsToWcs[6]
        ); // First column = [m00, m10, m20]
        Vector3 col1 = new Vector3(
            headPose.RotationFromHcsToWcs[1],
            headPose.RotationFromHcsToWcs[4],
            headPose.RotationFromHcsToWcs[7]
        ); // Second column = [m01, m11, m21]
        Vector3 col2 = new Vector3(
            headPose.RotationFromHcsToWcs[2],
            headPose.RotationFromHcsToWcs[5],
            headPose.RotationFromHcsToWcs[8]
        ); // Third column = [m02, m12, m22]

        // Create the Basis
        Basis rotation = new Basis(col0, col1, col2);

        // Create Transform3D from position and rotation
        HeadTransform = new Transform3D(rotation, position);
        HeadPoseConfidence = (int)headPose.Confidence;
        HeadTrackSessionUid = headPose.TrackSessionUid;
    }

    private void _update_gaze_data(UserState userState)
    {
        // Convert unified screen gaze
        UnifiedScreenGaze = new Vector2(
            userState.UnifiedScreenGaze.PointOfRegard.X,
            userState.UnifiedScreenGaze.PointOfRegard.Y
        );

        // Convert viewport gaze
        ViewportGaze = new Vector2(
            userState.ViewportGaze.NormalizedPointOfRegard.X,
            userState.ViewportGaze.NormalizedPointOfRegard.Y
        );

        // Confidence values
        UnifiedScreenConfidence = (int)userState.UnifiedScreenGaze.Confidence;
        ViewportConfidence = (int)userState.ViewportGaze.Confidence;
        GazeTimestamp = userState.TimestampInSeconds;
    }

    private void _update_camera_data(SimGameCameraState cameraState)
    {
        if (_api == null)
            return;

        // Compute the final camera transform using the API's method
        var cameraTransform = _api.ComputeSmoothSimGameCameraTransformParameters(cameraState);

        CameraPosition = new Vector3(
            -cameraTransform.XInMeters,
            cameraTransform.YInMeters,
            -cameraTransform.ZInMeters
        );

        // Beam uses +X left, +Y up, +Z forward. Godot cameras use +X right,
        // +Y up, -Z forward, so the basis change flips X and Z.
        var roll = Basis.Identity.Rotated(
            Vector3.Back,
            (float)-cameraTransform.RollInRadians
        );
        var yaw = Basis.Identity.Rotated(Vector3.Up, (float)cameraTransform.YawInRadians);
        var pitch = Basis.Identity.Rotated(
            Vector3.Right,
            (float)-cameraTransform.PitchInRadians
        );
        CameraRotation = roll * yaw * pitch;
    }

    private void _update_foveated_data(FoveatedRenderingState foveatedState)
    {
        FoveatedCenter = new Vector2(
            foveatedState.NormalizedFoveationCenter.X,
            foveatedState.NormalizedFoveationCenter.Y
        );

        FoveatedRadiusLevel1 = foveatedState.NormalizedFoveationRadii.RadiusLevel1;
        FoveatedRadiusLevel2 = foveatedState.NormalizedFoveationRadii.RadiusLevel2;
        FoveatedRadiusLevel3 = foveatedState.NormalizedFoveationRadii.RadiusLevel3;
        FoveatedRadiusLevel4 = foveatedState.NormalizedFoveationRadii.RadiusLevel4;

        FoveatedTimestamp = foveatedState.TimestampInSeconds;
    }

    // Public API methods (direct access to underlying API)
    public bool GetTrackingStatus()
    {
        return IsTracking;
    }

    public Vector2 GetUnifiedScreenGaze()
    {
        if (!IsTracking || _currentUserState.TimestampInSeconds == Constants.NullDataTimestamp)
            return Vector2.Zero;
        return UnifiedScreenGaze;
    }

    public Vector2 GetViewportGaze()
    {
        if (!IsTracking || _currentUserState.TimestampInSeconds == Constants.NullDataTimestamp)
            return Vector2.Zero;
        return ViewportGaze;
    }

    public void AttemptStartingTheBeamEyeTracker()
    {
        if (!_isInitialized || _api == null)
            return;
        _api.AttemptStartingTheBeamEyeTracker();
    }

    public bool StartRecenterSimGameCamera()
    {
        if (!_isInitialized || _api == null)
            return false;
        return _api.StartRecenterSimGameCamera();
    }

    public void StopRecenterSimGameCamera()
    {
        if (!_isInitialized || _api == null)
            return;
        _api.StopRecenterSimGameCamera();
    }

    // Input device style properties for easy access
    public Vector2 GetUnifiedScreenGazePosition()
    {
        return UnifiedScreenGaze;
    }

    public Vector2 GetViewportGazePosition()
    {
        return ViewportGaze;
    }

    public Vector2 GetFoveatedCenter()
    {
        return FoveatedCenter;
    }

    public float GetFoveatedInnerRadius()
    {
        return FoveatedRadiusLevel1;
    }

    public float GetFoveatedOuterRadius()
    {
        return FoveatedRadiusLevel4;
    }
}

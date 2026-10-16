using Godot;

namespace BeamEyeTrackerPlugin
{
    public partial class FollowHeadPoseBehaviour : Node3D
    {
        [Export]
        public Node3D TargetObject { get; set; }

        [Export]
        public bool ApplyPosition { get; set; } = true;

        [Export]
        public bool ApplyRotation { get; set; } = true;

        [Export]
        public float MinConfidence { get; set; } = 0.5f;

        private BeamEyeTrackerInputDevice _inputDevice;
        private bool _isTracking = false;
        private Vector3 _latestPosition = Vector3.Zero;
        private Vector3 _latestRotation = Vector3.Zero;
        private bool _hasValidPose = false;

        public override void _Ready()
        {
            if (TargetObject == null)
            {
                TargetObject = this;
            }

            _inputDevice = GetNode<BeamEyeTrackerInputDevice>(
                "/root/Node3D/BeamEyeTrackerInputDevice"
            );

            if (_inputDevice != null)
            {
                _inputDevice.HeadPoseUpdated += _on_head_pose_updated;
                _inputDevice.TrackingStatusChanged += _on_tracking_status_changed;
            }
        }

        public override void _ExitTree()
        {
            if (_inputDevice != null)
            {
                _inputDevice.HeadPoseUpdated -= _on_head_pose_updated;
                _inputDevice.TrackingStatusChanged -= _on_tracking_status_changed;
            }
        }

        public override void _Process(double delta)
        {
            if (TargetObject == null || !_isTracking || !_hasValidPose)
                return;

            // Apply the latest pose every frame
            if (ApplyPosition)
            {
                TargetObject.GlobalPosition = _latestPosition;
            }

            if (ApplyRotation)
            {
                TargetObject.GlobalRotation = _latestRotation;
            }
        }

        private void _on_head_pose_updated(
            Transform3D headTransform,
            int confidence,
            ulong trackSessionUid
        )
        {
            if (!_isTracking)
                return;

            // Check confidence
            if (confidence < (int)MinConfidence)
                return;

            // Store the latest pose data
            _latestPosition = headTransform.Origin;
            _latestRotation = headTransform.Basis.GetEuler();
            _hasValidPose = true;
        }

        private void _on_tracking_status_changed(bool isTracking)
        {
            _isTracking = isTracking;

            if (!isTracking)
            {
                // Reset to identity when tracking is lost
                _hasValidPose = false;
                _latestPosition = Vector3.Zero;
                _latestRotation = Vector3.Zero;
                TargetObject.GlobalPosition = Vector3.Zero;
                TargetObject.GlobalRotation = Vector3.Zero;
            }
        }
    }
}

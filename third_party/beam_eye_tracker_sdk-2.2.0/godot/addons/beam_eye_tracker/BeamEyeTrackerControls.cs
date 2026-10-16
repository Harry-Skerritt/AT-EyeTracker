using Godot;

namespace BeamEyeTrackerPlugin
{
    public partial class BeamEyeTrackerControls : Node
    {
        // Input action names
        public const string RECENTER_ACTION = "beam_eye_tracker_recenter";
        public const string TOGGLE_PAUSE_ACTION = "beam_eye_tracker_toggle_pause";
        public const string START_TRACKER_ACTION = "beam_eye_tracker_start";
        public const string STOP_TRACKER_ACTION = "beam_eye_tracker_stop";

        // Default key mappings
        public const string DEFAULT_RECENTER_KEY = "R";
        public const string DEFAULT_TOGGLE_PAUSE_KEY = "P";
        public const string DEFAULT_START_TRACKER_KEY = "F1";
        public const string DEFAULT_STOP_TRACKER_KEY = "F2";

        public override void _Ready()
        {
            _setup_input_actions();
        }

        private void _setup_input_actions()
        {
            // Create input actions if they don't exist
            if (!InputMap.HasAction(RECENTER_ACTION))
            {
                InputMap.AddAction(RECENTER_ACTION);
                var recenterEvent = new InputEventKey();
                recenterEvent.Keycode = Key.R;
                InputMap.ActionAddEvent(RECENTER_ACTION, recenterEvent);
            }

            if (!InputMap.HasAction(TOGGLE_PAUSE_ACTION))
            {
                InputMap.AddAction(TOGGLE_PAUSE_ACTION);
                var togglePauseEvent = new InputEventKey();
                togglePauseEvent.Keycode = Key.P;
                InputMap.ActionAddEvent(TOGGLE_PAUSE_ACTION, togglePauseEvent);
            }

            if (!InputMap.HasAction(START_TRACKER_ACTION))
            {
                InputMap.AddAction(START_TRACKER_ACTION);
                var startTrackerEvent = new InputEventKey();
                startTrackerEvent.Keycode = Key.F1;
                InputMap.ActionAddEvent(START_TRACKER_ACTION, startTrackerEvent);
            }

            if (!InputMap.HasAction(STOP_TRACKER_ACTION))
            {
                InputMap.AddAction(STOP_TRACKER_ACTION);
                var stopTrackerEvent = new InputEventKey();
                stopTrackerEvent.Keycode = Key.F2;
                InputMap.ActionAddEvent(STOP_TRACKER_ACTION, stopTrackerEvent);
            }
        }

        public void SetRecenterKey(string keyName)
        {
            if (InputMap.HasAction(RECENTER_ACTION))
            {
                InputMap.ActionEraseEvents(RECENTER_ACTION);
                var newEvent = new InputEventKey();
                newEvent.Keycode = _get_keycode_from_string(keyName);
                InputMap.ActionAddEvent(RECENTER_ACTION, newEvent);
            }
        }

        public void SetTogglePauseKey(string keyName)
        {
            if (InputMap.HasAction(TOGGLE_PAUSE_ACTION))
            {
                InputMap.ActionEraseEvents(TOGGLE_PAUSE_ACTION);
                var newEvent = new InputEventKey();
                newEvent.Keycode = _get_keycode_from_string(keyName);
                InputMap.ActionAddEvent(TOGGLE_PAUSE_ACTION, newEvent);
            }
        }

        public void SetStartTrackerKey(string keyName)
        {
            if (InputMap.HasAction(START_TRACKER_ACTION))
            {
                InputMap.ActionEraseEvents(START_TRACKER_ACTION);
                var newEvent = new InputEventKey();
                newEvent.Keycode = _get_keycode_from_string(keyName);
                InputMap.ActionAddEvent(START_TRACKER_ACTION, newEvent);
            }
        }

        public void SetStopTrackerKey(string keyName)
        {
            if (InputMap.HasAction(STOP_TRACKER_ACTION))
            {
                InputMap.ActionEraseEvents(STOP_TRACKER_ACTION);
                var newEvent = new InputEventKey();
                newEvent.Keycode = _get_keycode_from_string(keyName);
                InputMap.ActionAddEvent(STOP_TRACKER_ACTION, newEvent);
            }
        }

        public bool IsRecenterPressed()
        {
            return Input.IsActionJustPressed(RECENTER_ACTION);
        }

        public bool IsRecenterHeld()
        {
            return Input.IsActionPressed(RECENTER_ACTION);
        }

        public bool IsTogglePausePressed()
        {
            return Input.IsActionJustPressed(TOGGLE_PAUSE_ACTION);
        }

        public bool IsStartTrackerPressed()
        {
            return Input.IsActionJustPressed(START_TRACKER_ACTION);
        }

        public bool IsStopTrackerPressed()
        {
            return Input.IsActionJustPressed(STOP_TRACKER_ACTION);
        }

        public void ResetToDefaultKeys()
        {
            SetRecenterKey(DEFAULT_RECENTER_KEY);
            SetTogglePauseKey(DEFAULT_TOGGLE_PAUSE_KEY);
            SetStartTrackerKey(DEFAULT_START_TRACKER_KEY);
            SetStopTrackerKey(DEFAULT_STOP_TRACKER_KEY);
        }

        private Key _get_keycode_from_string(string keyName)
        {
            // Convert string to Key enum
            switch (keyName.ToUpper())
            {
                case "A": return Key.A;
                case "B": return Key.B;
                case "C": return Key.C;
                case "D": return Key.D;
                case "E": return Key.E;
                case "F": return Key.F;
                case "G": return Key.G;
                case "H": return Key.H;
                case "I": return Key.I;
                case "J": return Key.J;
                case "K": return Key.K;
                case "L": return Key.L;
                case "M": return Key.M;
                case "N": return Key.N;
                case "O": return Key.O;
                case "P": return Key.P;
                case "Q": return Key.Q;
                case "R": return Key.R;
                case "S": return Key.S;
                case "T": return Key.T;
                case "U": return Key.U;
                case "V": return Key.V;
                case "W": return Key.W;
                case "X": return Key.X;
                case "Y": return Key.Y;
                case "Z": return Key.Z;
                case "F1": return Key.F1;
                case "F2": return Key.F2;
                case "F3": return Key.F3;
                case "F4": return Key.F4;
                case "F5": return Key.F5;
                case "F6": return Key.F6;
                case "F7": return Key.F7;
                case "F8": return Key.F8;
                case "F9": return Key.F9;
                case "F10": return Key.F10;
                case "F11": return Key.F11;
                case "F12": return Key.F12;
                case "SPACE": return Key.Space;
                case "ENTER": return Key.Enter;
                case "ESCAPE": return Key.Escape;
                case "TAB": return Key.Tab;
                case "SHIFT": return Key.Shift;
                case "CTRL": return Key.Ctrl;
                case "ALT": return Key.Alt;
                default: return Key.R; // Default to R if unknown
            }
        }
    }
} 
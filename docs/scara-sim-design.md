# SCARA Simulator Design Document

## 1. Purpose

This document describes a redesigned SCARA simulator with two operating modes:

1. Record/Train mode
2. Run/Animate mode

The goal is to support both interactive robot teaching and playback of the recorded motion using forward kinematics, while separating the robot model, kinematics logic, input controls, and file I/O into clear classes.

The current project already has a working forward-kinematics animation in `src/main.cpp`. This design refactors the behavior into a cleaner architecture for future growth.

## 2. High-level product behavior

### Mode 1: Record/Train

In this mode, the user can define motion by guiding the robot interactively.

The user can:

- manually set or adjust `theta1`, `theta2`, and `theta3`
- click on a target point in the workspace
- use inverse kinematics (IK) to compute the required joint angles automatically
- drag or place the robot end effector/source point to define a path
- record a series of target states as a trajectory
- save the recorded joint angles to a binary file (and optionally an object/debug file)

The saved result is a sequence of joint configurations:

```text
theta1, theta2, theta3
theta1, theta2, theta3
theta1, theta2, theta3
...
```

### Mode 2: Run/Animate

In this mode:

- the application loads the recorded trajectory file
- the robot animates through each saved configuration
- the arm is drawn and updated using forward kinematics (FK)
- the motion is replayed frame by frame similarly to the current code

## 3. Core design principles

- Separation of concerns
  - robot geometry is separate from motion logic
  - kinematics is separate from UI
  - file persistence is separate from runtime animation
- Modular classes
  - no logic should be hardcoded inside a single `main` function
- Reusable mathematics
  - FK and IK routines should be defined in one place
- Clean UI state machine
  - app mode transitions should be explicit and easy to manage

## 4. Target architecture

The application will be organized into the following major components.

### 4.1 AppState / ModeController

Responsible for switching between application modes and handling global lifecycle behavior.

Responsibilities:

- keep current mode: `RecordMode` or `RunMode`
- handle keyboard shortcuts and menu navigation
- validate state transitions
- trigger mode-specific logic

Suggested API:

```cpp
class AppState {
public:
	enum class Mode { Record, Run };

	void SetMode(Mode mode);
	Mode GetMode() const;
	bool IsRecording() const;
	bool IsRunning() const;
};
```

### 4.2 MenuController

Responsible for menu and UI actions.

Responsibilities:

- show toolbar or menu options
- allow switching between Record and Run mode
- handle file open/save actions
- start/stop animation playback
- enter/exit training capture

Suggested API:

```cpp
class MenuController {
public:
	void Draw();
	void HandleInput();
	void OnSwitchToRecord();
	void OnSwitchToRun();
	void OnLoadTrajectory();
	void OnSaveTrajectory();
};
```

### 4.3 ScaraArm

Represents a single robot arm as a geometric object.

Responsibilities:

- maintain link lengths (`L1`, `L2`, `L3`)
- maintain joint angles (`theta1`, `theta2`, `theta3`)
- compute the current pose using forward kinematics
- draw the arm on screen
- support manual control of joints
- support target point alignment and preview

Suggested API:

```cpp
class ScaraArm {
public:
	ScaraArm(float l1, float l2, float l3);

	void SetJointAngles(float theta1, float theta2, float theta3);
	void SetJointAngle(int index, float value);
	void UpdatePoseFromJoints();

	Vector2 GetJoint1WorldPos() const;
	Vector2 GetJoint2WorldPos() const;
	Vector2 GetJoint3WorldPos() const;
	Vector2 GetEndEffectorWorldPos() const;

	void Draw() const;

	// link lengths
	float L1() const;
	float L2() const;
	float L3() const;

private:
	float m_l1;
	float m_l2;
	float m_l3;
	float m_theta1;
	float m_theta2;
	float m_theta3;
	Vector2 m_origin;

	Vector2 m_joint1;
	Vector2 m_joint2;
	Vector2 m_joint3;
	Vector2 m_endEffector;
};
```

### 4.4 KinematicsCalculator

Contains all math for FK and IK.

Responsibilities:

- forward kinematics from joint angles to end-effector position
- inverse kinematics from target point to joint angles
- validation of reachable targets
- elbow-up/elbow-down solution selection
- optional tool orientation handling for `theta3`

Angles passed to these functions are in degrees. Inverse kinematics treats
`toolAngleDeg` as the end-effector's absolute orientation, solves the first two
links to the corresponding wrist point, then derives `theta3`. If the inputs
are invalid or that wrist point is unreachable, it returns `{0, 0, 0}`.
`IsReachable` checks whether a point is reachable when all three link
orientations are free.

Suggested API:

```cpp
class KinematicsCalculator {
public:
	struct Pose2D {
		float x;
		float y;
	};

	struct JointAngles {
		float theta1;
		float theta2;
		float theta3;
	};

	static Pose2D ForwardKinematics(float theta1, float theta2, float theta3,
								   float l1, float l2, float l3);

	static JointAngles InverseKinematics(float x, float y, float l1, float l2, float l3,
										bool elbowUp = true,
										float toolAngleDeg = 0.0f);

	static bool IsReachable(float x, float y, float l1, float l2, float l3);
};
```

### 4.5 Trajectory / TrainingSession

Represents a recorded sequence of target states.

Responsibilities:

- store a list of joint-angle poses
- append new point to the current trajectory
- support editing and removal
- expose the list for playback

Suggested API:

```cpp
class Trajectory {
public:
	void AddPose(float theta1, float theta2, float theta3);
	void Clear();
	size_t Count() const;
	const std::vector<KinematicsCalculator::JointAngles>& Data() const;

private:
	std::vector<KinematicsCalculator::JointAngles> m_poses;
};
```

### 4.6 TrajectorySerializer / FileIO

Responsible for reading and writing the recorded trajectory.

Responsibilities:

- save the trajectory to binary format
- load the trajectory from binary format
- optionally export to `.obj`/CSV for debugging or visualization
- maintain file compatibility across versions

Suggested file output:

```text
trajectory.bin
```

Binary file structure idea:

```text
uint32_t version
uint32_t count
for each pose:
	float theta1
	float theta2
	float theta3
```

Optional debug export:

```text
trajectory.obj
```

This could contain a simple polyline or point cloud representation of the recorded end-effector positions for visualization.

Suggested API:

```cpp
class TrajectorySerializer {
public:
	bool SaveBinary(const std::string& path, const Trajectory& trajectory) const;
	bool LoadBinary(const std::string& path, Trajectory& trajectory) const;

	bool SaveObj(const std::string& path, const Trajectory& trajectory) const;
};
```

### 4.7 Interaction / InputController

Handles user input for both training and playback modes.

Responsibilities:

- capture mouse clicks for target selection
- map mouse positions to workspace coordinates
- adjust joint angles with keyboard or sliders
- apply IK for auto-generation
- trigger trajectory capture

Suggested API:

```cpp
class InputController {
public:
	void Update();
	void HandleMouseClick(Vector2 mouseWorldPos);
	void HandleJointKeyInput(int key, bool pressed);
	void ApplyIKFromTarget(Vector2 targetWorldPos);
};
```

## 5. Detailed mode design

## 5.1 Record/Train mode

This mode is used to teach or record robot motion.

### User actions

- set joint angles manually
- observe robot pose in real time
- click target position in the workspace
- run IK to compute joint angles automatically
- record intermediate target points to the trajectory
- save trajectory to binary file

### Core workflow

1. User selects `Record` mode.
2. The robot is displayed in the workspace.
3. The user can:
   - drag sliders or use keys to control `theta1`, `theta2`, `theta3`
   - click a target `x, y` location to compute IK automatically
   - use source/target points to define a movement sequence
4. The system uses FK to display the resulting arm pose.
5. When the user confirms a point, the system records the current joint state.
6. The result is appended to the trajectory.
7. The trajectory can be saved as binary for playback.

### Manual joint control

A control panel can allow users to adjust each joint angle individually.

Example controls:

- `theta1` slider or keyboard input
- `theta2` slider or keyboard input
- `theta3` slider or keyboard input
- step size like `±1°` or `±5°`

These angles update the robot pose immediately.

### Click target + IK

When the user clicks a point in the workspace:

- convert mouse position to the robot’s working coordinates
- call `KinematicsCalculator::InverseKinematics()`
- compute `theta1`, `theta2`, and `theta3`
- set the arm to those joint angles
- optionally display a preview of the target solution

### Training capture

This is the main data collection step.

A user may record a pose when:

- clicking `Record Pose`
- pressing a key like `Space`
- automatically sampling while moving along a path

Each recorded pose becomes one row in the trajectory.

## 5.2 Run/Animate mode

This mode loads a saved trajectory and replays it.

### Workflow

1. User selects `Run` mode.
2. User chooses a trajectory file.
3. The file is loaded by `TrajectorySerializer`.
4. The `Trajectory` is stored as a sequence of joint-angle states.
5. The robot begins playback from the first state.
6. Each frame updates the robot to the current target pose.
7. The animation uses forward kinematics to draw the arm.

### Playback logic

The playback process is similar to the current code:

- read current target angle triplet
- compute each link direction from the current joint angles
- draw all links and end effector using trig functions
- smoothly interpolate to the next pose if needed
- advance to the next saved step when the current pose is reached

This is effectively the same concept already implemented in `src/main.cpp`, but moved into a structured `RunMode` component.

## 6. Proposed class interaction model

### Runtime composition

```text
AppState
 ├── MenuController
 ├── InputController
 ├── ScaraArm
 ├── KinematicsCalculator
 ├── Trajectory
 ├── TrajectorySerializer
 └── Renderer
```

### Data flow

#### Record mode data flow

```text
User input -> InputController
		  -> ScaraArm.SetJointAngles()
		  -> KinematicsCalculator::ForwardKinematics()
		  -> Renderer.Draw()
		  -> Trajectory.AddPose()
		  -> TrajectorySerializer.SaveBinary()
```

#### Run mode data flow

```text
trajectory.bin -> TrajectorySerializer.LoadBinary()
			 -> Trajectory
			 -> RunMode.Play()
			 -> ScaraArm.SetJointAngles()
			 -> KinematicsCalculator::ForwardKinematics()
			 -> Renderer.Draw()
```

## 7. Robot model and graphics

The arm should be represented as a separate entity from the simulation logic.

### Robot geometry

The robot has:

- base point at the origin or screen center
- link 1 of length `L1`
- link 2 of length `L2`
- link 3 of length `L3`
- end effector point

### Better graphics requirements

The arm should be drawn with:

- thicker lines for links
- colored circles or joints
- end-effector symbol or target marker
- visual target point for training
- optional tool orientation line
- optional waypoint sequence display

### Graphics responsibilities

The renderer should draw:

- workspace boundary
- base frame
- robot links
- joints
- target point(s)
- trajectory path preview
- current selected pose

The geometry should not be mixed into the kinematic calculation class.

## 8. IK design for coordinate-based teaching

This is an important feature for the Record mode.

### Inputs to IK

- target point `(x, y)` in workspace coordinates
- optional tool orientation angle for `theta3`
- robot link lengths `L1`, `L2`, `L3`

### IK behavior

The IK solver computes the joint angles needed to place the end effector at the target point.

For a planar SCARA arm, the common approach is:

1. compute the radial distance from the base to target
2. check reachability using the link lengths
3. solve `theta2` using the law of cosines
4. solve `theta1` using the target angle and link geometry
5. compute `theta3` based on desired tool orientation or leave fixed

This allows the user to click a target point rather than manually entering all angles.

### Reachability rules

If the target is outside the robot’s reach:

- show a visual warning
- reject IK solution
- prevent recording invalid pose

## 9. Data model

### Joint state record

```cpp
struct JointPose {
	float theta1;
	float theta2;
	float theta3;
};
```

### Trajectory file record

```text
count
pose1.theta1
pose1.theta2
pose1.theta3
pose2.theta1
pose2.theta2
pose2.theta3
...
```

### Optional waypoints

```cpp
struct Waypoint {
	float x;
	float y;
	float theta3;
};
```

This is useful if the user trains by moving the tool to a location and then storing the end-effector target rather than the raw joint values.

## 10. UI / UX design

### Record mode UI

- left panel: joint angle controls
- right panel: trajectory list
- center panel: robot workspace
- toolbar:
  - New trajectory
  - Record pose
  - Save trajectory
  - Load trajectory
  - Switch to Run mode

### Run mode UI

- file selection panel
- play/pause/stop controls
- speed slider
- playback progress indicator
- workspace view

## 11. Event flow examples

### Case A: User manually sets angles

1. User adjusts `theta1` slider
2. `ScaraArm` updates internals
3. `KinematicsCalculator::ForwardKinematics()` computes end-effector position
4. `Renderer` draws updated robot pose
5. User records pose
6. `Trajectory` saves `theta1, theta2, theta3`

### Case B: User clicks target point

1. User clicks world coordinate `(x, y)`
2. `InputController` converts mouse coordinate to workspace coordinate
3. `KinematicsCalculator::InverseKinematics()` computes feasible joint angles
4. `ScaraArm` is updated with those `theta` values
5. The user confirms and records the pose

### Case C: Run playback

1. User loads binary file with recorded states
2. `RunMode` sets `currentIndex = 0`
3. Each frame updates the robot toward the next pose
4. `ScaraArm` draws the arm using FK
5. Once all states are reached, playback stops

## 12. File format choice

The project needs a practical binary format because trajectory data is a sequence of floating point values.

### Recommended format

- primary file: `.bin`
- versioned and simple
- can be read quickly and stored compactly

### Why not only OBJ?

An OBJ file is useful for geometry or visual export, but not ideal for runtime robot state capture because:

- it is human-readable but not designed for numeric motion sequences
- it adds structure and parsing overhead for animation data
- it is less compact than a dedicated binary trajectory format

Therefore, use:

- `.bin` for runtime training data
- `.obj` only as optional export/debug output

## 13. Recommended class breakdown summary

### Required classes

- `AppState`
- `MenuController`
- `InputController`
- `ScaraArm`
- `KinematicsCalculator`
- `Trajectory`
- `TrajectorySerializer`
- `Renderer`
- `RunMode`
- `RecordMode`

### Optional classes

- `TrajectoryEditor`
- `WaypointManager`
- `UIControlPanel`
- `RobotWorkspace`
- `MotionPlaybackController`

## 14. Implementation roadmap

### Phase 1: Core model

- create `ScaraArm`
- create `KinematicsCalculator`
- implement FK and IK
- validate with sample points

### Phase 2: Record mode

- create `RecordMode`
- add slider and keyboard controls
- add target click and IK auto-solve
- record poses to `Trajectory`
- save to `.bin`

### Phase 3: Run mode

- create `RunMode`
- load trajectory file
- play frame-by-frame
- animate using FK

### Phase 4: Visualization

- upgrade graphics rendering for better robotic appearance
- draw target marker, path preview, and tool orientation
- add smooth interpolation between poses

### Phase 5: Advanced features

- support drag-to-draw trajectories
- support undo/remove pose
- support multiple saved trajectories
- support export to `.obj` for visual debugging

## 15. Final design intent

The final application should behave like a real robot teaching and playback tool:

- In training mode, users define motion by controlling the arm or selecting workspace targets.
- In playback mode, users reuse the saved path and see the robot animate exactly as trained.

This clean architecture keeps the robot geometry, kinematics, motion recording, and animation playback separated, making the simulator easier to extend and more robust than the current single-file implementation.

## 16. Simplified conceptual summary

```text
Record/Train mode:
	user controls robot -> solve IK -> save theta states -> write binary file

Run/Animate mode:
	read binary file -> load trajectory -> apply FK -> animate arm motion
```

This is the core loop of the SCARA simulator design.

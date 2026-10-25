# SCARA Simulator

A lightweight C++ desktop simulator for a 3-degree-of-freedom SCARA robot. The project uses raylib for rendering and focuses on teaching a robot motion path, saving that trajectory, and replaying it as an animation.

## Project overview

This simulator is designed to help visualize how a SCARA arm moves in a 2D workspace using forward kinematics (FK) and inverse kinematics (IK). The application includes:

- an interactive robot arm with multiple joint angles
- a training/recording workflow for building a motion path
- playback of saved motion sequences
- a simple mode-based UI for managing robot operation

The project is organized around a small state-machine architecture, with separate components for the arm model, trajectory storage, file I/O, work area rendering, and app modes.

[![Watch Demo](demo/demo.png)](demo/demo.mp4)

## Features

- 3-axis SCARA robot arm visualization
- Forward kinematics to draw the arm from joint angles
- Inverse kinematics using workspace click targets
- Manual joint adjustment with keyboard controls
- Record mode for defining a pose sequence
- Run mode for animating a saved trajectory
- Binary trajectory serialization with `scaramotion.bin`
- Demo motion fallback when no saved trajectory is present
- Cross-platform build setup using CMake, with Windows/MSVC support included

## Requirements

- CMake 3.25 or newer
- C++17 compatible compiler
- Visual Studio 2022 on Windows (recommended)
- Git

The repository includes a bundled Windows raylib dependency in `libs/raylib-6.0_win64_msvc16`.

## Installation and build

1. Clone the repository:

   ```bash
   git clone https://github.com/singht-codes-byte/scara-simulator.git
   cd scara-simulator
   ```

2. Configure the project with CMake:

   ```bash
   cmake -S . -B build
   ```

3. Build the project:

   ```bash
   cmake --build build --config Debug
   ```

   Or open the generated `build/SCARASIM.slnx` / Visual Studio solution in Visual Studio and build it there.

4. Run the executable:

   ```bash
   .\build\Debug\SCARASIM.exe
   ```

   or use the generated output in the build folder for your selected configuration.

## Usage

When the app starts, it opens a 1024x768 window and begins in the idle state.

### Idle mode

From the main menu you can choose:

- `Record` to define a new motion path
- `Run` to replay a saved trajectory

### Record mode

In record mode, the robot arm is editable and the following controls are available:

- `Q` / `W`: rotate joint 1
- `A` / `S`: rotate joint 2
- `Z` / `X`: rotate joint 3
- Mouse click in the work area: computes an IK target and sets the robot pose based on the clicked point
- `Save`: writes the current trajectory to `scaramotion.bin`
- `Clear`: clears the current trajectory
- `Next` / `Prev`: move through saved poses
- `Update Pos`: stores the current pose to the trajectory
- `Back`: returns to the idle state

The current joint angles and step count are displayed on-screen while recording.

### Run mode

When entering run mode, the app attempts to load `scaramotion.bin`. If a saved trajectory exists, it replays the motion. If not, it loads a built-in demo path to demonstrate the robot movement.

Controls:

- `Back`: returns to idle mode
- `Esc`: exits the application

## Project structure

```text
.
├── CMakeLists.txt
├── README.md
├── docs/
│   ├── scara-future-work-coordinate-trajectory.md
│   ├── scara-joint-math.md
│   └── scara-sim-design.md
├── libs/
│   └── raylib-6.0_win64_msvc16/
├── src/
│   ├── AppState.*
│   ├── IdleMode.*
│   ├── KinematicsCalculator.*
│   ├── RecordMode.*
│   ├── RunMode.*
│   ├── ScaraArm.*
│   ├── Trajectory.*
│   ├── TrajectorySerializer.*
│   ├── WorkArea.*
│   └── main.cpp
└── build/
```

## Notes

- The current implementation is a simulation and educational tool, not a production robotics controller.
- Trajectory data is saved in the project working directory as `scaramotion.bin` when the user saves a motion.
- The code and design notes in `docs/` describe the intended architecture and future extensions for the robot simulator.

## License

This project is provided as-is for learning and experimentation. Please check the repository and bundled library licenses for the exact terms of use.

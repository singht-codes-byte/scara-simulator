set(PROJECT_SOURCES
    src/AppState.cpp
    src/IdleMode.cpp
    src/KinematicsCalculator.cpp
    src/MenuController.cpp
    src/main.cpp
    src/RayButton.cpp
    src/RecordMode.cpp
    src/RunMode.cpp
    src/ScaraArm.cpp
    src/Trajectory.cpp
    src/TrajectorySerializer.cpp
    src/WorkArea.cpp
)
source_group("Source Files"    FILES        ${PROJECT_SOURCES})

set(PROJECT_HEADERS
    src/AppState.h
    src/IMode.h
    src/IdleMode.h
    src/KinematicsCalculator.h
    src/MenuController.h
    src/RayButton.h
    src/RecordMode.h
    src/RunMode.h
    src/ScaraArm.h
    src/Trajectory.h
    src/TrajectorySerializer.h
    src/WorkArea.h
)
source_group("Header Files"    FILES        ${PROJECT_HEADERS})

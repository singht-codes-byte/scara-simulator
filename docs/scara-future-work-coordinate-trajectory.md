# Future work: converting target coordinates into joint angles for the SCARA arm

This document explains how the current motion system works and how it can be extended when the robot is driven by target coordinates instead of joint angles.

## 1. Current model: angle-based motion array

In the current code, each motion step is stored as a target joint angle triplet:

```cpp
int motion_arr[N_O_ROT][3] = {
	51,125,184,
	30,-123,93,
	...
};
```

The code interprets this as:

```cpp
motion_arr[i][0] -> j3 target angle
motion_arr[i][1] -> j2 target angle
motion_arr[i][2] -> j1 target angle
```

Then the robot animates by moving each angle toward the target value, one degree at a time:

```cpp
j1_phi = (motion_arr[i][2] > k1) ? j1_phi + 1 : j1_phi - 1;
j2_phi = (motion_arr[i][1] > k2) ? j2_phi + 1 : j2_phi - 1;
j3_phi = (motion_arr[i][0] > k3) ? j3_phi + 1 : j3_phi - 1;
```

This is a simple trajectory definition based on joint-space commands.

## 2. Problem when the input is a coordinate

If the user gives the robot a target coordinate such as:

```text
(x, y) = (160, 70)
```

then the code does not know directly what `theta1`, `theta2`, and `theta3` should be.

This is the inverse kinematics problem.

The robot must solve:

- given end-effector position `(x, y)`
- find the required joint angles `(theta1, theta2, theta3)`

## 3. Why inverse kinematics is needed

The current code uses forward kinematics:

```text
x = L1 cos(theta1) + L2 cos(theta1 + theta2) + L3 cos(theta1 + theta2 + theta3)
y = L1 sin(theta1) + L2 sin(theta1 + theta2) + L3 sin(theta1 + theta2 + theta3)
```

This tells us where the end effector will be if the angles are known.

For coordinate-based control, the direction is reversed:

```text
given (x, y) -> compute (theta1, theta2, theta3)
```

This is called inverse kinematics (IK).

## 4. SCARA simplification for this robot

This robot is a planar SCARA arm, so the main position problem is 2D:

- `L1 = 100`
- `L2 = 50`
- `L3 = 10`

The first two joints usually determine the end-effector position, while the third joint handles tool orientation or extra offset.

For a 2-link planar arm, the end-effector position is approximately:

```text
x = L1 cos(theta1) + L2 cos(theta1 + theta2)
y = L1 sin(theta1) + L2 sin(theta1 + theta2)
```

This is the most common SCARA position model.

## 5. The standard IK approach for a 2-link planar arm

Let:

```text
r = sqrt(x^2 + y^2)
```

This is the radial distance from the base to the target.

The elbow angle is found using the law of cosines:

```text
cos(theta2) = (L1^2 + L2^2 - r^2) / (2 * L1 * L2)
```

or equivalently, depending on the chosen arm convention,

```text
cos(theta2) = (r^2 - L1^2 - L2^2) / (2 * L1 * L2)
```

Then:

```text
theta2 = atan2(±sqrt(1 - cos(theta2)^2), cos(theta2))
```

This produces the elbow-up or elbow-down configuration.

Once `theta2` is known, `theta1` is computed using:

```text
theta1 = atan2(y, x) - atan2(L2 sin(theta2), L1 + L2 cos(theta2))
```

This gives the base rotation needed to reach the target.

## 6. Handling the third joint

In this program, `j3` is a small link that rotates with the cumulative angle:

```cpp
j3_x = (j3_l)*cos((j3_phi + j2_phi + j1_phi) * PI / 180);
j3_y = (j3_l)*sin((j3_phi + j2_phi + j1_phi) * PI / 180);
```

So `j3` is effectively part of the tool orientation.

If the target is a coordinate but the end-effector orientation is also important, then:

```text
theta3 = desired_tool_angle - (theta1 + theta2)
```

This is because the third joint adds rotation to the whole arm.

If the tool orientation is not important, then `theta3` can simply be fixed or ignored for that motion step.

## 7. How a coordinate-based motion array would be represented

Instead of storing only angles, a future version could store target waypoints in Cartesian space:

```cpp
struct Waypoint {
	float x;
	float y;
	float tool_angle_deg;
};
```

Then the robot would do:

```cpp
Waypoint path[] = {
	{100, 80, 0},
	{140, 120, 20},
	{180, 60, -15},
	{120, 30, 10}
};
```

At runtime, each waypoint would be converted to joint angles by inverse kinematics before animation.

## 8. Example implementation idea

A future version could use a function like this:

```cpp
void solveIK(float x, float y, float toolAngleDeg, float &theta1, float &theta2, float &theta3)
{
	// 1. compute target reach
	float r = sqrt(x*x + y*y);

	// 2. compute elbow angle (choose elbow-up or elbow-down)
	float cosT2 = (r*r - j1_l*j1_l - j2_l*j2_l) / (2.0f * j1_l * j2_l);
	cosT2 = fmax(-1.0f, fmin(1.0f, cosT2));
	float t2 = acos(cosT2);

	// 3. compute base angle
	float t1 = atan2(y, x) - atan2(j2_l * sin(t2), j1_l + j2_l * cos(t2));

	// 4. compute tool orientation joint
	theta1 = t1 * 180.0f / PI;
	theta2 = t2 * 180.0f / PI;
	theta3 = toolAngleDeg - (theta1 + theta2);
}
```

Then the motion loop would do:

```cpp
for each waypoint:
	solveIK(waypoint.x, waypoint.y, waypoint.tool_angle_deg, theta1, theta2, theta3);
	move joints toward theta1, theta2, theta3;
```

This means the motion array can be defined in coordinates while the robot still works internally in joint angles.

## 9. Recommended future architecture

A clean design would be:

1. Keep a list of Cartesian waypoints
2. Convert each waypoint to joint angles using IK
3. Store the calculated joint angles in a temporary motion array
4. Animate using the existing joint-angle interpolation logic

This would let the user control the robot by coordinate targets while reusing the current forward-kinematics visualizer.

## 10. Benefits of this future work

This would make the arm more usable in real robotics scenarios because users often think in coordinates, such as:

- move to `(120, 80)`
- move to `(150, 100)`
- pick object at `(90, 40)`

Instead of manually specifying a list of joint angles.

## 11. Important caveats

A few things must be considered before implementing this:

- target may be unreachable if `r > L1 + L2`
- target may have multiple valid solutions (elbow-up vs elbow-down)
- the arm may hit singularity when the link configuration becomes straight
- if the tool orientation matters, a legible convention must be chosen for `theta3`

## 12. Summary

The current system stores target angles directly, which is simple and works well for animation.

For coordinate-based control, the system needs inverse kinematics:

- convert Cartesian target `(x, y)` into `(theta1, theta2)`
- optionally derive `theta3` from tool orientation
- then feed those computed angles into the existing joint movement logic

This is the natural next step for making the SCARA simulator more realistic and user-friendly.

In short:

```text
angle-based target -> current implementation
coordinate-based target -> future implementation using inverse kinematics
```

# SCARA joint math and end-effector motion

This document explains the geometry behind the 3-joint SCARA-style arm in `src/main.cpp`.

## 1. What the code is modeling

The arm has three rotational joints:

- `j1_phi` : joint 1 angle
- `j2_phi` : joint 2 angle
- `j3_phi` : joint 3 angle

and three link lengths:

- `j1_l = 100`
- `j2_l = 50`
- `j3_l = 10`

The code is using forward kinematics: given joint angles and link lengths, it computes the end-effector position.

The core idea is:

- joint 1 rotates the first link from the base
- joint 2 rotates the second link relative to the first
- joint 3 rotates the third link relative to the second

The final tip position is the vector sum of all three link offsets.

## 2. The actual math used in the code

The code computes each link's x/y offset using cosine and sine:

```cpp
j1_x = (j1_l) * cos(j1_phi * PI / 180);
j1_y = (j1_l) * sin(j1_phi * PI / 180);

j2_x = (j2_l) * cos((j2_phi + j1_phi) * PI / 180);
j2_y = (j2_l) * sin((j2_phi + j1_phi) * PI / 180);

j3_x = (j3_l) * cos((j3_phi + j2_phi + j1_phi) * PI / 180);
j3_y = (j3_l) * sin((j3_phi + j2_phi + j1_phi) * PI / 180);
```

These are the key formulas:

- Link 1 direction: `theta1 = j1_phi`
- Link 2 direction: `theta1 + theta2 = j1_phi + j2_phi`
- Link 3 direction: `theta1 + theta2 + theta3 = j1_phi + j2_phi + j3_phi`

So the endpoint position is:

```text
x = L1 cos(theta1) + L2 cos(theta1 + theta2) + L3 cos(theta1 + theta2 + theta3)
y = L1 sin(theta1) + L2 sin(theta1 + theta2) + L3 sin(theta1 + theta2 + theta3)
```

where:

- `L1 = j1_l = 100`
- `L2 = j2_l = 50`
- `L3 = j3_l = 10`

This is the standard planar forward-kinematics equation for a 3-link arm.

## 3. Why the angles add together

The reason the code adds the angles is because each joint is not independent in the world frame. Each new link is attached to the previous one.

If the arm has:

- `theta1 = 30°`
- `theta2 = 45°`
- `theta3 = 20°`

then the second link is rotated by `30° + 45° = 75°` relative to the global x-axis, and the third link is rotated by `30° + 45° + 20° = 95°` relative to the global x-axis.

That is exactly why the code uses:

```cpp
(j2_phi + j1_phi)
(j3_phi + j2_phi + j1_phi)
```

Each angle is cumulative.

## 4. End-effector position in the code

The final end-effector location is computed as the sum of the three link vectors:

```cpp
DrawText(TextFormat("END EFFECTOR x = %f and y = %f", j3_x + j2_x + j1_x, j3_y + j2_y + j1_y), ...);
```

So the end position is:

```text
px = L1 cos(theta1) + L2 cos(theta1 + theta2) + L3 cos(theta1 + theta2 + theta3)
py = L1 sin(theta1) + L2 sin(theta1 + theta2) + L3 sin(theta1 + theta2 + theta3)
```

This is the exact forward kinematics result.

## 5. Screen-space coordinate note

The code draws the arm on the screen using `x_cen` and `y_cen` as the origin:

```cpp
x = x_cen;
y = y_cen;
```

Then it draws each segment as:

```cpp
DrawLine((int)x, (int)y, (int)(x + j1_x), (int)(y - j1_y), WHITE);
```

Notice the subtraction on `y`:

- the math still uses standard trigonometric coordinates
- but the screen uses a y-axis that points downward

So the visual result is the same geometry, just mirrored in the screen coordinate system.

## 6. How the code moves the joints over time

The program does not directly jump to the target angles. It animates them step by step.

This block is the movement logic:

```cpp
if (j1_phi == motion_arr[i][2])
	o3 = 1;
else
	j1_phi = (motion_arr[i][2] > k1) ? j1_phi + 1 : j1_phi - 1;
```

The same pattern is used for `j2_phi` and `j3_phi`.

So the robot moves by ±1 degree per frame toward the desired target angle.

The sequence is:

1. update joint 3 toward its target
2. update joint 2 toward its target
3. update joint 1 toward its target
4. when all three match, go to the next entry in `motion_arr`

This is essentially angle interpolation, not inverse kinematics.

## 7. The target motion array

`motion_arr` stores a sequence of desired joint angles.

Example:

```cpp
int motion_arr[N_O_ROT][3] = {
	51,125,184,
	30,-123,93,
	...
};
```

Each row is interpreted as:

```text
[theta3, theta2, theta1]
```

because the code later accesses:

```cpp
motion_arr[i][0] -> j3 target
motion_arr[i][1] -> j2 target
motion_arr[i][2] -> j1 target
```

This is a little non-intuitive because the order is `[j3, j2, j1]`, but it is consistent with the code.

## 8. Compact summary

The robot in this program uses standard planar forward kinematics:

```text
x = L1 cos(theta1) + L2 cos(theta1 + theta2) + L3 cos(theta1 + theta2 + theta3)
y = L1 sin(theta1) + L2 sin(theta1 + theta2) + L3 sin(theta1 + theta2 + theta3)
```

with:

- `theta1 = j1_phi`
- `theta2 = j2_phi`
- `theta3 = j3_phi`
- `L1 = 100, L2 = 50, L3 = 10`

The code computes each link vector in the local rotated frame, then sums them to get the end-effector position.

That is the mathematical basis for the arm motion shown on screen.

## 9. Useful mental model

Think of each link as a vector:

- `v1 = (L1 cos(theta1), L1 sin(theta1))`
- `v2 = (L2 cos(theta1 + theta2), L2 sin(theta1 + theta2))`
- `v3 = (L3 cos(theta1 + theta2 + theta3), L3 sin(theta1 + theta2 + theta3))`

The end-effector position is:

```text
p = v1 + v2 + v3
```

This is the core principle behind the whole robot animation.

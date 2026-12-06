# Physics Calculator | C++ Computational Mechanics

An early educational C++ project combining programming practice with classical mechanics. It provides a console-based interface for exploring kinematics, two-dimensional vectors, projectile motion and force-driven motion. The original source comments describe the goal of checking physics homework calculations computationally.

**C++ · Object-oriented programming · Numerical simulation · Gnuplot · Scientific visualization**

## Saved simulation outputs

![Projectile trajectory plotted from the archived position data](docs/images/projectile-trajectory.svg)

**Projectile motion:** 101 archived coordinate pairs, with a maximum sampled height of 3,081.14 m. The last recorded sample is at horizontal distance 8,603.65 m and height 37.2807 m; it is not the exact landing point. The original input settings were not saved alongside this file.

![Velocity plotted against time from the archived velocity data](docs/images/velocity-time.svg)

**Constant acceleration:** 17 recorded samples, from 20 m/s at 0 s to 36 m/s at 8 s, consistent with 2 m/s² acceleration.

Both figures were regenerated directly from the repository's original [position data](position_data.dat) and [velocity data](velocity_data.dat). They are visualizations of archived data, not screenshots or results of a newly executed build.

## What the code demonstrates

| Module | Implemented approach |
| --- | --- |
| Kinematics | Displacement, velocity, acceleration and constant-acceleration equations |
| Projectile motion | Horizontal and vertical velocity components, flight time, horizontal range and sampled trajectory |
| Vector operations | Polar-to-Cartesian conversion, component-wise summation and resultant magnitude |
| Force simulation | Sum applied vectors, calculate acceleration using Newton's second law, step velocity and position |
| Visualization | Export sampled values to .dat files and issue Gnuplot commands |
| Object-oriented design | Vector class, constructors, encapsulated magnitude/angle, Force composition and Friction/Tension inheritance examples |

## Mathematical model

For an ideal projectile launched from level ground with no drag, the position is given by:

```text
x(t) = v0 cos(theta) t
y(t) = v0 sin(theta) t - 0.5 g t^2
T    = 2 v0 sin(theta) / g
R    = v0^2 sin(2 theta) / g
g    = 9.8 m/s^2
```

The force simulation uses a velocity-first, semi-implicit Euler update with a fixed timestep:

```text
Fnet = sum of applied force vectors
a    = Fnet / mass
v[n+1] = v[n] + a * dt
x[n+1] = x[n] + v[n+1] * dt
```

The stored source variants use different timesteps (0.1 s in Physics.cpp, 0.5 s in PhyscsGPT.cpp). Gravity is not automatically added to the general force simulation: include applicable forces in its input. These models omit drag, contact dynamics and other real-world effects.

## Source map

| File | Role |
| --- | --- |
| [Physics.cpp](Physics.cpp) | Main calculator variant, menus and force simulation |
| [PhyscsGPT.cpp](PhyscsGPT.cpp) | Alternate historical calculator variant; includes a simulation function, but its force menu is not connected |
| [vectors.h](vectors.h) | 2D vector class interface |
| [Vectors.cpp](Vectors.cpp) | Component calculation, vector sum and resultant angle |
| [Force.h](Force.h) | Force, Friction and Tension class examples; not evidence of a complete force library |
| [position_data.dat](position_data.dat) / [velocity_data.dat](velocity_data.dat) | Historical numerical outputs |
| [docs/images](docs/images) | Plots regenerated from the original data |

## Reproduction and verification

The historical target was Windows with MinGW g++ and Gnuplot available on PATH. Install those tools, inspect the source, and use a disposable working copy so the original .dat files are preserved.

There are two source files with separate main functions: **do not compile them into one executable.** The more self-contained alternate source is a candidate for a first local build:

```powershell
g++ -std=c++11 -Wall -Wextra PhyscsGPT.cpp Vectors.cpp -o physics-calculator.exe
.\physics-calculator.exe
```

This command has not been executed during the documentation update and is not a verified clean build. The original code uses Windows-specific _popen/_pclose and cls. Gnuplot is required for interactive plotting. Physics.cpp has a mismatched brace/default block, undeclared functions at their call sites, a case-mismatched duplicate header include and a vector construction that requires a missing default constructor. Local fixes would be required before using it as a build target.

Avoid executing the old committed EXE files without establishing provenance; compile from reviewed source instead.

### Reference cases for local tests

| Case | Inputs | Expected analytical result |
| --- | --- | --- |
| Constant acceleration | v0 = 20 m/s, a = 2 m/s², t = 8 s | v = 36 m/s |
| Position | x0 = 0, v0 = 0, a = 2 m/s², t = 3 s | x = 9 m |
| Projectile | v0 = 20 m/s, angle = 45°, level ground | Range approximately 40.82 m |
| Vector resultant | 3 at 0°, 4 at 90° | Magnitude 5, angle approximately 53.13° |
| Constant applied force | 2 kg, 4 N along +x, initially at rest, 1 s | Continuous solution v = 2 m/s, x = 1 m; discrete result differs with timestep |

These are mathematical reference values, not recorded passing tests.

## Known limitations and next steps

- Resultant direction uses atan(y/x), rather than atan2(y,x), so quadrant and zero-component cases need correction.
- Some input paths lack robust validation, including zero mass/time and negative force counts; some menu choices are incomplete.
- Average-velocity argument order, projectile plot labels, velocity-return paths and force-loop timestamp semantics warrant review.
- For a maintained edition, isolate pure calculations from console I/O, fix the build, validate units and edge cases, add automated tests and optionally replace external plotting with portable data visualization.
- The historical source explicitly identifies AI-assisted plotting code; preserve that attribution.

This repository is a learning artifact, not a validated scientific or engineering solver. The original application code, executables and historical numerical files are unchanged by this documentation update.

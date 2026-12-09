# 462V Program

Custom no-template competition code for VEX V5RC team 462V HWR Vengeance, 2025-26 season (Push Back).

## Results

- **MS World Championship** - Technology Division Finalists, 1st seed with 57999D Delta
- **Cali R4 MS States** - Semifinalists, 4th seed with 4863A APEX

## Robot

- Ruiguan design
- 6 motor drive, 450 RPM, 3.25" wheels
- 2 motor intake, transfer, and scoring

- 2 tri-state pistons
- 1 piston matchload mech (doinker)
- 1 piston wing

- 1 IMU

## PID system

Every move and turn runs on PID, but instead of one set of constants there's a table of them, each tuned at a different distance.

- **Drive** - 4 PIDs tuned at 5, 17, 34 and 52 inches
- **Turns** - 8 PIDs tuned at 5, 17, 37, 65, 90, 130, 160 and 180 degrees

When a move starts, it picks the first PID in the table whose threshold is bigger than the distance. A 12 inch drive uses the one tuned at 17, and a 40 inch drive uses the one tuned at 34. The tables are in `include/global.hpp`.

During a drive, the left and right sides each run their own PID, and a heading PID on the IMU keeps the robot straight. The integral only builds while the error is inside a set range, so it doesn't wind up on long moves. Moves also have a slew at the start, a settle time at the end, and interrupts that run a function partway through, like starting the intake 5 inches into a drive.

## Why so many PIDs?

One set of PID constants never worked for us. PIDs tuned for long moves would overshoot short ones, and kPs tuned for short moves would oscillate on long ones. We took the most basic fix: tuning a separate set for each distance. This codebase was built upon the idea of prioritizing understandability, quick development, and simple troubleshooting rather than perfect autonomous accuracy. It let us make competitive autos and we kept it.

We decided not to use odometry. Odom was heavy, and with a PID tuned for every distance plus the IMU holding heading, plain relative moves were pretty accurate for our autons. Like every localization algorithm we considered, odom would also take a while to implement without a template.

8823A used a similar setup during Change Up (2020-21), picking PID constants from a lookup table based on target distance. You can read about it [here](https://shreyaterala.github.io/portfolio/project/pid/).

## Gain scheduling

The obvious improvement is to interpolate between the PIDs. Our table is already a simple form of gain scheduling, but there are few VEX examples of the interpolated version. Instead of picking one PID, you would blend the constants of the two closest tuned distances, so a 40 inch drive would get something between the 34 and 52 inch PIDs.

The catch is that each PID was tuned as a set, so blending them can give a combination that was never tested. Doing it right would mean tuning every PID by the same rules, so the constants change predictably from one distance to the next. Developing those rules requires testing and analysis of how each the terms affect each other

## Tuning

With 12 PIDs, tuning had to be fast, so we made a separate program just for it. Take a look at the [462V-PID-Tuner](https://github.com/kesonjin/2026-462V-PIDTuner) code to see how the PIDs were tuned quickly. It lets you change constants from the controller, run a test move at each distance, and print the values out ready to paste into the tables.

However, there are new algorithms in V5RC that automatically tune PID with zero human input. I would recommend that you check those out as well, notably:

- 285C's [`auto-pid.cpp`](https://github.com/JaukG9/Override-285C/blob/main/src/robot/auto-pid.cpp)
- 901E's ([PR #8](https://github.com/29ken/vex-901e/pull/8))
- OkapiLib's [`PIDTuner`](https://okapilib.github.io/OkapiLib/classokapi_1_1PIDTuner.html)

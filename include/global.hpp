#pragma once

#include <cmath>
#include <string>
#include <functional>
#include "PID.hpp"
#include "routines.h"

// Robot constants
inline const double wheel_diameter = 3.25; // Inches
inline const double gear_ratio = 48.0/36.0; // Driven over driving

// Calculated constants
inline const double wheel_circumference = wheel_diameter * M_PI; // Inches
inline const double deg_per_in = (360.0 * gear_ratio) / wheel_circumference; // Multiply to go inches to degrees
inline const double in_per_deg = wheel_circumference / (360.0 * gear_ratio); // Multiply to go degrees to inches

// PIDs
// Each table goes top to bottom and uses the first one where the distance is under threshold
// PID(kP, kI, kD, integral upper, integral lower), integral only builds when error is between lower and upper
struct UnitPID {
  PID objectPID;
  double threshold;
};

inline UnitPID leftPID[] = {
  {PID(0.028624, 0.002743, 0.217011, 40.3644, 0.8556), 10},    // Tuned at 5 inches
  {PID(0.020225, 0.000709, 0.084262, 62.9497, 2.70795), 24},   // Tuned at 17 inches
  {PID(0.015882, 0.00056, 0.063258, 244.329, 62.9138), 45},    // Tuned at 34 inches, still about 5 off
  {PID(0.012864, 0.002281, 0.042646, 180.424, 173.189), 9999}, // Tuned at 52 inches, still about 5 off
};

inline UnitPID rightPID[] = {
  {PID(0.028624, 0.002743, 0.217011, 40.3644, 0.8556), 10},    // Tuned at 5 inches
  {PID(0.020225, 0.000709, 0.084262, 62.9497, 2.70795), 24},   // Tuned at 17 inches
  {PID(0.015882, 0.00056, 0.063258, 244.329, 62.9138), 45},    // Tuned at 34 inches
  {PID(0.012864, 0.002726, 0.042646, 121.424, 58.6361), 9999}, // Tuned at 52 inches
};

inline UnitPID turnPID[] = {
  {PID(0.83703, 0.058958, 9.65281, 4.5317, 0.2), 10},         // Tuned at 5 degrees
  {PID(0.456157, 0.014307, 4.55, 5, 0.4), 24},                // Tuned at 17 degrees
  {PID(0.384212, 0.014797, 3.5814, 8.32643, 0.408817), 50},   // Tuned at 37 degrees
  {PID(0.292003, 0.010071, 2.98547, 12.483, 0.608213), 80},   // Tuned at 65 degrees
  {PID(0.261575, 0.009868, 2.48634, 13.011, 2.73549), 110},   // Tuned at 90 degrees
  {PID(0.225093, 0.008732, 2.14698, 15.3922, 3.67763), 150},  // Tuned at 130 degrees
  {PID(0.188962, 0.00763, 1.82234, 24.2965, 8.72483), 170},   // Tuned at 160 degrees
  {PID(0.134857, 0.008232, 1.25949, 35.7173, 18.0736), 9999}, // Tuned at 180 degrees
};

// Keeps the robot straight during moves
inline PID headingPID = PID(0.1, 0.01, 0, 99999, 1.5);

inline int lpidIndex = 0;
inline int rpidIndex = 0;
inline int tpidIndex = 0;

// Driving
inline const int deadzone = 3;

// Program variables
inline double heading = 0, left_drive = 0.0, right_drive = 0.0;
inline double move_settle_time = 150; // ms the robot has to sit at the target before a move ends
inline double turn_settle_time = 75;  // Same thing for turns, used to count 2x so old 150 is 75 now

// Odometry stuff, odom is WIP and not used right now see odometry.cpp
inline double odom_x = 0, odom_y = 0, odom_deg = 0;
inline double radius;
inline double dc, db, dtheta, dl, dr, dx, dy, ddeg;
inline double c = 0, b = 0, theta = 0, l = 0, r = 0;
inline double prev_c = c, prev_b = b, prev_theta = theta, prev_l = l, prev_r = r;

// Auton selection
// The brain selector is unused right now, both of these stay false and autonomous() picks the auton
inline bool isBrainAutonSelecting = false;
inline bool isControllerAutonSelecting = false;

inline int current = 1;
struct Slot {
    std::string name;
    std::function<void()> func;
};

// slot6 and slot7 are empty so dont pick them if you turn the selector on
inline Slot slots[] = {
    {"L43", L43},
    {"R43", R43},
    {"counterSAWP", counterSAWP},
    {"R45", R45},
    {"Onlymove", onlymove},
    {"slot6"},
    {"slot7"},
    {"skillssafe", skillssafe}
};

const int SLOT_COUNT = sizeof(slots) / sizeof(slots[0]);

enum Screen { MAIN, SUB, CONFIRM };
enum Category { CAT_NONE, CAT_LEFT, CAT_RIGHT, CAT_ONLYMOVE, CAT_SAWP };

// Program flags
inline bool doinker_flag = false;
inline bool wing_flag = false;
inline bool descore_flag = false;
inline bool selecting_side = false;
inline bool finish_select = false;
inline bool heading_flag = true;         // Turns heading correction on or off during moves
inline bool interruption_OR_flag = false; // If true interrupts fire when either side hits the point instead of both
inline bool macroBypass = false;          // Stops driver control while a macro is driving
inline bool keepOuttaking = false;

// Lets the PID code know if its in a move or a turn and if an interrupt is waiting
enum AutonState {
  MOVING,
  TURNING,
  INTERRUPT_MOVE,
  INTERRUPT_TURN,
};
inline AutonState auton_state = MOVING;

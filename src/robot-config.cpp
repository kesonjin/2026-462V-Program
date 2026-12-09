#include "vex.h"
using namespace vex;

// Devices
brain brain1;
controller controller1;
inertial inertial1 = inertial(PORT15);

// Drive motors
motor LF = motor(PORT13, ratio6_1, true);
motor LB = motor(PORT14, ratio6_1, true);
motor LT = motor(PORT12, ratio6_1, true);

motor RF = motor(PORT19, ratio6_1, false);
motor RB = motor(PORT17, ratio6_1, false);
motor RT = motor(PORT18, ratio6_1, false);

// Intake motors
motor intakeL = motor(PORT2, ratio6_1, false);
motor intakeR = motor(PORT9, ratio6_1, true);

// Pneumatics
pneumatics pneumaticTSVertical = pneumatics(brain1.ThreeWirePort.G);
pneumatics pneumaticTSHorizontal = pneumatics(brain1.ThreeWirePort.D);
pneumatics pneumaticDoinker = pneumatics(brain1.ThreeWirePort.E);
pneumatics pneumaticWing = pneumatics(brain1.ThreeWirePort.F);
pneumatics pneumaticDescore = pneumatics(brain1.ThreeWirePort.C);

// Groups
motor_group LDrive = motor_group(LF, LB, LT);
motor_group RDrive = motor_group(RF, RB, RT);

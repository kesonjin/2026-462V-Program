#pragma once

#include "v5.h"
#include "v5_vcs.h"
using namespace vex;

// Devices
extern brain brain1;
extern controller controller1;
extern inertial inertial1;

// Drive Motors
extern motor LF;
extern motor LB;
extern motor LT;
extern motor RF;
extern motor RB;
extern motor RT;
extern motor_group LDrive;
extern motor_group RDrive;

// Intake
extern motor intakeL;
extern motor intakeR;

// Pneumatics
extern pneumatics pneumaticTSVertical;
extern pneumatics pneumaticTSHorizontal;
extern pneumatics pneumaticDoinker;
extern pneumatics pneumaticWing;
extern pneumatics pneumaticDescore;

void vexcodeInit(void);
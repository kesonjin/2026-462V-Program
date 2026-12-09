/*----------------------------------------------------------------------------*/
/*                                                                            */
/*    Module:       main.cpp                                                  */
/*    Author:       462V                                                      */
/*    Created:      9/9/2025, 3:02:21 PM                                      */
/*    Description:  462V competition program                                  */
/*                                                                            */
/*----------------------------------------------------------------------------*/

#include "vex.h"
using namespace vex;
competition Competition;

void initializeRandomSeed(){
  int systemTime = brain1.Timer.systemHighResolution();
  double batteryCurrent = brain1.Battery.current();
  double batteryVoltage = brain1.Battery.voltage(voltageUnits::mV);

  // Combine these values into a single integer
  int seed = int(batteryVoltage + batteryCurrent * 100) + systemTime;

  // Set the seed
  srand(seed);
}

void vexcodeInit() {
  // Initializing random seed
  initializeRandomSeed();
}

void playVexcodeSound(const char *soundName) {
  printf("VEXPlaySound:%s\n", soundName);
  wait(5, msec);
}

/*----------------------------------------------------------------------------*/

// Arcade drive, left stick forward and back, right stick turns
void drive(void) {
  double fwd_pos = controller1.Axis3.position();
  double turn_pos = controller1.Axis1.position();
  int left_deadzone_flag = 0;
  int right_deadzone_flag = 0;

  double left_raw = fwd_pos + turn_pos;
  double right_raw = fwd_pos - turn_pos;

  if (fabs(left_raw) < deadzone) left_deadzone_flag = 1;
  if (fabs(right_raw) < deadzone) right_deadzone_flag = 1;

  if (left_deadzone_flag) {
    left_drive = 0;
  }
  else {
    left_drive = left_raw * 0.12; // Percent to volts
  }

  if (right_deadzone_flag) {
    right_drive = 0;
  }
  else {
    right_drive = right_raw * 0.12;
  }

  LDrive.spin(forward, left_drive, volt);
  RDrive.spin(forward, right_drive, volt);
}

/*----------------------------------------------------------------------------*/

void autonomous(void) {

  // Uncomment the one you want to run
  if (!isBrainAutonSelecting && !isControllerAutonSelecting) {
    L43();
    // R43();

    // R45();

    // L4BALL();
    // R4BALL();

    // counterSAWP();

    // onlymove();
    // freetest();
  }

  // Brain selector, unused right now
  else {
    slots[current - 1].func();
  }
}

void usercontrol(void) {
  heading_flag = false;

  while(1) {
    if (!macroBypass) {
      // Driving
      drive();
      if (abs(controller1.Axis3.position()) < 2 && abs(controller1.Axis1.position()) < 2) {
        LDrive.stop(brake);
        RDrive.stop(brake);
      }
      
      // Intake, R2 is TSblock, R1 is TSlong, B and A are TStop at 12V and 9V
      // Down outtakes
      if (controller1.ButtonR2.pressing()) {
        keepOuttaking = false;
        intakeL.spin(forward, 12, volt);
        intakeR.spin(forward, 12, volt);
        TSblock();
      }
      else if (controller1.ButtonR1.pressing()) {
        keepOuttaking = false;
        intakeL.spin(forward, 12, volt);
        intakeR.spin(forward, 12, volt);
        TSlong();
      }
      else if (controller1.ButtonDown.pressing()) {
        keepOuttaking = false;
        intakeL.spin(reverse, 12, volt);
        intakeR.spin(reverse, 12, volt);
      }
      else if (controller1.ButtonB.pressing()) {
        keepOuttaking = false;
        intakeL.spin(forward, 12, volt);
        intakeR.spin(forward, 12, volt);
        TStop();
      }
      else if (controller1.ButtonA.pressing()) {
        keepOuttaking = false;
        intakeL.spin(forward, 9, volt);
        intakeR.spin(forward, 9, volt);
        TStop();
      }
      else if (!keepOuttaking) {
        intakeL.stop(brake);
        intakeR.stop(brake);
      }
    }
    wait(20, msec);
  }
}

void pre_auton(void) {
  // Clearing encoders
  LDrive.resetPosition();
  RDrive.resetPosition();
  
  // Inertial calibration
  inertial1.calibrate();

  while (inertial1.isCalibrating()) {
    brain1.Screen.clearScreen();
    brain1.Screen.print("Inertial Calibrating");
    wait(50, msec);
  }

  // Brain selector, unused right now see autonSelection.cpp
  // if (isBrainAutonSelecting) {
  //   initBrainSelector();
  //   autonomous();
  // }
  // if (isControllerAutonSelecting) {
  //   initBrainSelector();
  //   autonomous();
  // }
}

int main() {
  Competition.autonomous(autonomous);
  Competition.drivercontrol(usercontrol);
  pre_auton();

  // Odom is WIP so its not started, see odometry.cpp
  // thread odom_thread = thread(track);

  // Pneumatics and macros
  controller1.ButtonL1.pressed(wing);
  controller1.ButtonL2.pressed(doinker);
  controller1.ButtonX.pressed(descore);
  controller1.ButtonLeft.pressed(scoreLow);

  while (1) { // Prevent main from exiting
    wait(100, msec);
  }
}
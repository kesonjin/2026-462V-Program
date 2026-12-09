#include "vex.h"

// Intake
// Speed is percent, dividing by 8.33 turns it into volts so 100 is 12V
void intakePct(double speed) {
  intakeL.spin(forward, speed / 8.333334, volt);
  intakeR.spin(forward, speed / 8.333334, volt);
}

void intake() {
  intakePct(100);
}

void outtakePct(double speed) {
  intakeL.spin(reverse, speed / 8.333334, volt);
  intakeR.spin(reverse, speed / 8.333334, volt);
}

void outtake() {
  outtakePct(100);
}

void notake() {
  intakeL.stop(brake);
  intakeR.stop(brake);
}

// Pneumatics
// Doinker and descore cant both be out so each one pulls the other in first
void doinker() {
  doinker_flag = !doinker_flag;
  if (doinker_flag) {
    if (descore_flag) {
      descore_flag = false;
      pneumaticDescore.close();
      wait(350,msec);
    }
    pneumaticDoinker.open();
  }
  if (!doinker_flag) pneumaticDoinker.close();
}

void wing() {
  wing_flag = !wing_flag;
  if (wing_flag) pneumaticWing.open();
  if (!wing_flag) pneumaticWing.close();
}

void descore() {
  descore_flag = !descore_flag;
  if (descore_flag) {
    if (doinker_flag) {
      doinker_flag = false;
      pneumaticDoinker.close();
      wait(350,msec);
    }
    pneumaticDescore.open();
  }
  if (!descore_flag) pneumaticDescore.close();
}

void unjam() {
  outtake();
  wait(200,msec);
  intake();
}

// TS pistons pick where the blocks go
void TSblock() {
  pneumaticTSVertical.close();
  pneumaticTSHorizontal.close();
}

void TSlong() {
  pneumaticTSVertical.open();
  pneumaticTSHorizontal.close();
}

void TStop() {
  pneumaticTSVertical.close();
  pneumaticTSHorizontal.open();
}

// Combos so they can be passed as interrupt callbacks
void notakeandblock() {
  notake();
  TSblock();
}

void intakeandblock() {
  intake();
  TSblock();
}

// Driver macros
// Backs up a bit and outtakes into the low goal, bound to Left on the controller
void scoreLow() {
  macroBypass = true;
  keepOuttaking = true;
  move_interrupt(100, -5.15, 0.6, 3, outtake);
  macroBypass = false;
}

// Not bound to a button right now
void returnBlocks() {
  TSlong();
  outtake();
  wait(250,msec);
  TSblock();
  intake();
  wait(400,msec);
}

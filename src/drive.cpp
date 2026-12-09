#include "vex.h"

// Sets the target heading to wherever the robot is pointing right now, use after squaring on a wall
void reset_heading() {
  heading = inertial1.rotation();
}

// Grabs the turn PID for this many degrees so you can override it for one turn
// Always call resetConstants() on it after
PID* getTurnPID(double degrees) {
  for (int i = 0; i < (int)(sizeof(turnPID) / sizeof(turnPID[0])); i++) {
    if (fabs(degrees) < turnPID[i].threshold) {
      return &turnPID[i].objectPID;
    }
  }
  return &turnPID[0].objectPID;
}

// Picks which PID out of the tables in global.hpp to use based on distance or degrees
void setPID(double input) {
  if (auton_state == MOVING || auton_state == INTERRUPT_MOVE) {
    for (int i = 0; i < (int)(sizeof(leftPID) / sizeof(leftPID[0])); i++) {
      if (fabs(input) < leftPID[i].threshold) {
        lpidIndex = rpidIndex = i;
        break;
      }
    }
  }
  else if (auton_state == TURNING || auton_state == INTERRUPT_TURN) {
    for (int i = 0; i < (int)(sizeof(turnPID) / sizeof(turnPID[0])); i++) {
      if (fabs(input) < turnPID[i].threshold) {
        tpidIndex = i;
        break;
      }
    }
  }
}

// Drives straight d inches
// speed is max percent, t is timeout in seconds, s is how many loops of slew at the start
// Holds heading with headingPID when heading_flag is true
void move(double speed, double d, double t, int s) {
  // Set fresh every time so an interrupt that never fired cant leave it stuck
  auton_state = MOVING;
  LB.resetPosition();
  RB.resetPosition();

  double target_position = d * deg_per_in;
  double lout = 0, rout = 0, correction = 0;
  int timeout = 0, slew_cnt = s, settle_cnt = 0;

  setPID(d);
  leftPID[lpidIndex].objectPID.resetState();
  rightPID[rpidIndex].objectPID.resetState();

  while (1) {
    lout = leftPID[lpidIndex].objectPID.calculate(target_position, LB.position(degrees));
    rout = rightPID[rpidIndex].objectPID.calculate(target_position, RB.position(degrees));
    correction = headingPID.calculate(heading, inertial1.rotation());

    if      (lout > speed * 0.12)  lout = speed * 0.12;
    else if (lout < -speed * 0.12) lout = -speed * 0.12;
    if      (rout > speed * 0.12)  rout = speed * 0.12;
    else if (rout < -speed * 0.12) rout = -speed * 0.12;

    if (heading_flag) {
      if (correction > 0) rout -= 2 * correction;
      else                lout += 2 * correction;
    }

    if (slew_cnt > s - 1) {
      lout /= 2.3;
      rout /= 2.3;
      slew_cnt--;
      wait(15, msec);
    }
    else if (slew_cnt > 0) {
      lout /= 1.5;
      rout /= 1.5;
      slew_cnt--;
      wait(15, msec);
    }

    LDrive.spin(forward, lout, volt);
    RDrive.spin(forward, rout, volt);

    if ((fabs(leftPID[lpidIndex].objectPID.error) <= 5 &&
         fabs(rightPID[rpidIndex].objectPID.error) <= 5) ||
         timeout > t * 1000) {
      settle_cnt += 15;
      if (settle_cnt > move_settle_time || timeout > t * 1000) break;
    }
    else {
      settle_cnt = 0;
    }

    wait(15, msec);
    timeout += 15;
  }

  LDrive.resetPosition();
  RDrive.resetPosition();
  LDrive.stop(hold);
  RDrive.stop(hold);
}

// Turns input_rotation degrees from the current target heading, positive is right
// heading keeps the absolute target so small errors dont stack up over the auton
void turn(double speed, double input_rotation, double t, int s) {
  // Set fresh every time so an interrupt that never fired cant leave it stuck
  auton_state = TURNING;
  double target_rotation = heading + input_rotation;
  double out = 0;
  int timeout = 0, slew_cnt = s, settle_cnt = 0;
  heading += input_rotation;

  setPID(target_rotation);
  turnPID[tpidIndex].objectPID.resetState();

  while (1) {
    out = turnPID[tpidIndex].objectPID.calculate(target_rotation, inertial1.rotation());

    if      (out > speed * 0.12)  out = speed * 0.12;
    else if (out < -speed * 0.12) out = -speed * 0.12;

    if (slew_cnt > s - 1) {
      out /= 2.3;
      slew_cnt--;
      wait(15, msec);
    }
    else if (slew_cnt > 0) {
      out /= 1.5;
      slew_cnt--;
      wait(15, msec);
    }

    LDrive.spin(forward, out, volt);
    RDrive.spin(reverse, out, volt);

    if (fabs(turnPID[tpidIndex].objectPID.error) <= 0.9 || timeout > t * 1000) {
      settle_cnt += 5; // Loop is 5ms so this matches real time now
      if (settle_cnt > turn_settle_time || timeout > t * 1000) break;
    }
    else {
      settle_cnt = 0;
    }

    timeout += 5;
    wait(5, msec);
  }

  LDrive.stop(hold);
  RDrive.stop(hold);
}

// Same as move but runs callback once the robot has gone interruptionPt inches
// Good for timing intake or pneumatics mid drive without stopping
void move_interrupt(double speed, double d, double t, double interruptionPt, std::function<void()> callback, int s) {
  // Set fresh every time so an interrupt that never fired cant leave it stuck
  auton_state = MOVING;
  LB.resetPosition();
  RB.resetPosition();

  double target_position = d * deg_per_in;
  double lout = 0, rout = 0, correction = 0;
  int timeout = 0, slew_cnt = s, settle_cnt = 0;

  setPID(d);
  leftPID[lpidIndex].objectPID.resetState();
  rightPID[rpidIndex].objectPID.resetState();
  leftPID[lpidIndex].objectPID.setInterrupt(d, interruptionPt, callback);

  while (1) {
    lout = leftPID[lpidIndex].objectPID.calculate(target_position, LB.position(degrees));
    rout = rightPID[rpidIndex].objectPID.calculate(target_position, RB.position(degrees));
    correction = headingPID.calculate(heading, inertial1.rotation());

    if      (lout > speed * 0.12)  lout = speed * 0.12;
    else if (lout < -speed * 0.12) lout = -speed * 0.12;
    if      (rout > speed * 0.12)  rout = speed * 0.12;
    else if (rout < -speed * 0.12) rout = -speed * 0.12;

    if (heading_flag) {
      if (correction > 0) rout -= 2 * correction;
      else                lout += 2 * correction;
    }

    if (slew_cnt > s - 1) {
      lout /= 2.3;
      rout /= 2.3;
      slew_cnt--;
      wait(15, msec);
    }
    else if (slew_cnt > 0) {
      lout /= 1.5;
      rout /= 1.5;
      slew_cnt--;
      wait(15, msec);
    }

    LDrive.spin(forward, lout, volt);
    RDrive.spin(forward, rout, volt);

    if ((fabs(leftPID[lpidIndex].objectPID.error) <= 5 &&
         fabs(rightPID[rpidIndex].objectPID.error) <= 5) ||
         timeout > t * 1000) {
      settle_cnt += 15;
      if (settle_cnt > move_settle_time || timeout > t * 1000) break;
    }
    else {
      settle_cnt = 0;
    }

    if (auton_state == INTERRUPT_MOVE) {
      leftPID[lpidIndex].objectPID.checkInterrupt(
        leftPID[lpidIndex].objectPID.error,
        rightPID[rpidIndex].objectPID.error);
    }

    wait(15, msec);
    timeout += 15;
  }

  LDrive.resetPosition();
  RDrive.resetPosition();
  LDrive.stop(hold);
  RDrive.stop(hold);
}

// Two callback version, the order doesnt matter it sorts them
void move_interrupt(double speed, double d, double t, double interruptionPt1, std::function<void()> callback1,
                    double interruptionPt2, std::function<void()> callback2, int s) {
  // Set fresh every time so an interrupt that never fired cant leave it stuck
  auton_state = MOVING;
  LB.resetPosition();
  RB.resetPosition();

  double target_position = d * deg_per_in;
  double lout = 0, rout = 0, correction = 0;
  int timeout = 0, slew_cnt = s, settle_cnt = 0;
  bool fired1 = false;

  double pt_a = interruptionPt1, pt_b = interruptionPt2;
  std::function<void()> cb_a = callback1, cb_b = callback2;
  // Sort so pt_a is the one that fires first
  if (fabs(pt_b) < fabs(pt_a)) {
    std::swap(pt_a, pt_b);
    std::swap(cb_a, cb_b);
  }

  setPID(d);
  leftPID[lpidIndex].objectPID.resetState();
  rightPID[rpidIndex].objectPID.resetState();
  leftPID[lpidIndex].objectPID.setInterrupt(d, pt_a, cb_a);

  while (1) {
    lout = leftPID[lpidIndex].objectPID.calculate(target_position, LB.position(degrees));
    rout = rightPID[rpidIndex].objectPID.calculate(target_position, RB.position(degrees));
    correction = headingPID.calculate(heading, inertial1.rotation());

    if      (lout > speed * 0.12)  lout = speed * 0.12;
    else if (lout < -speed * 0.12) lout = -speed * 0.12;
    if      (rout > speed * 0.12)  rout = speed * 0.12;
    else if (rout < -speed * 0.12) rout = -speed * 0.12;

    if (heading_flag) {
      if (correction > 0) rout -= 2 * correction;
      else                lout += 2 * correction;
    }

    if (slew_cnt > s - 1) {
      lout /= 2.3;
      rout /= 2.3;
      slew_cnt--;
      wait(15, msec);
    }
    else if (slew_cnt > 0) {
      lout /= 1.5;
      rout /= 1.5;
      slew_cnt--;
      wait(15, msec);
    }

    LDrive.spin(forward, lout, volt);
    RDrive.spin(forward, rout, volt);

    if ((fabs(leftPID[lpidIndex].objectPID.error) <= 5 &&
         fabs(rightPID[rpidIndex].objectPID.error) <= 5) ||
         timeout > t * 1000) {
      settle_cnt += 15;
      if (settle_cnt > move_settle_time || timeout > t * 1000) break;
    }
    else {
      settle_cnt = 0;
    }

    if (auton_state == INTERRUPT_MOVE) {
      leftPID[lpidIndex].objectPID.checkInterrupt(
        leftPID[lpidIndex].objectPID.error,
        rightPID[rpidIndex].objectPID.error);

      // First one fired so arm the second one
      if (auton_state == AutonState::MOVING && !fired1) {
        fired1 = true;
        leftPID[lpidIndex].objectPID.setInterrupt(d, pt_b, cb_b);
      }
    }

    wait(15, msec);
    timeout += 15;
  }

  LDrive.resetPosition();
  RDrive.resetPosition();
  LDrive.stop(hold);
  RDrive.stop(hold);
}

// Same as turn but with a callback partway through
void turn_interrupt(double speed, double input_rotation, double t, double interruptionPt, std::function<void()> callback, int s) {
  // Set fresh every time so an interrupt that never fired cant leave it stuck
  auton_state = TURNING;
  double target_rotation = heading + input_rotation;
  double out = 0;
  int timeout = 0, slew_cnt = s, settle_cnt = 0;
  heading += input_rotation;

  setPID(target_rotation);
  turnPID[tpidIndex].objectPID.resetState();
  turnPID[tpidIndex].objectPID.setInterrupt(target_rotation, interruptionPt, callback);

  while (1) {
    out = turnPID[tpidIndex].objectPID.calculate(target_rotation, inertial1.rotation());

    if      (out > speed * 0.12)  out = speed * 0.12;
    else if (out < -speed * 0.12) out = -speed * 0.12;

    if (slew_cnt > s - 1) {
      out /= 2.3;
      slew_cnt--;
      wait(15, msec);
    }
    else if (slew_cnt > 0) {
      out /= 1.5;
      slew_cnt--;
      wait(15, msec);
    }

    LDrive.spin(forward, out, volt);
    RDrive.spin(reverse, out, volt);

    if (fabs(turnPID[tpidIndex].objectPID.error) <= 0.9 || timeout > t * 1000) {
      settle_cnt += 5;
      if (settle_cnt > 300 || timeout > t * 1000) break;
    }
    else {
      settle_cnt = 0;
    }

    if (auton_state == INTERRUPT_TURN) {
      turnPID[tpidIndex].objectPID.checkInterrupt(turnPID[tpidIndex].objectPID.error);
    }

    timeout += 5;
    wait(5, msec);
  }

  LDrive.stop(hold);
  RDrive.stop(hold);
}

// Move that lets headingPID actually curve the robot
// Both drive PIDs use the average of both sides so they dont fight the heading correction
// Change heading before calling it and use the callbacks to ramp headingPID in and out
void move_curve(double speed, double d, double t,
                double interruptionPt1, std::function<void()> callback1,
                double interruptionPt2, std::function<void()> callback2,
                int s) {
  // Set fresh every time so an interrupt that never fired cant leave it stuck
  auton_state = MOVING;
  LB.resetPosition();
  RB.resetPosition();

  double target_position = d * deg_per_in;
  double lout = 0, rout = 0, correction = 0;
  int timeout = 0, slew_cnt = s, settle_cnt = 0;
  bool fired1 = false;

  double pt_a = interruptionPt1, pt_b = interruptionPt2;
  std::function<void()> cb_a = callback1, cb_b = callback2;
  if (fabs(pt_b) < fabs(pt_a)) {
    std::swap(pt_a, pt_b);
    std::swap(cb_a, cb_b);
  }

  setPID(d);
  leftPID[lpidIndex].objectPID.resetState();
  rightPID[rpidIndex].objectPID.resetState();
  leftPID[lpidIndex].objectPID.setInterrupt(d, pt_a, cb_a);

  while (1) {
    // Average of both sides so the heading PID is the only thing steering
    double avg_pos = (LB.position(degrees) + RB.position(degrees)) / 2.0;

    lout = leftPID[lpidIndex].objectPID.calculate(target_position, avg_pos);
    rout = rightPID[rpidIndex].objectPID.calculate(target_position, avg_pos);
    correction = headingPID.calculate(heading, inertial1.rotation());

    if      (lout > speed * 0.12)  lout = speed * 0.12;
    else if (lout < -speed * 0.12) lout = -speed * 0.12;
    if      (rout > speed * 0.12)  rout = speed * 0.12;
    else if (rout < -speed * 0.12) rout = -speed * 0.12;

    if (heading_flag) {
      if (correction > 0) rout -= 2 * correction;
      else                lout += 2 * correction;
    }

    if (slew_cnt > s - 1) {
      lout /= 2.3;
      rout /= 2.3;
      slew_cnt--;
      wait(15, msec);
    }
    else if (slew_cnt > 0) {
      lout /= 1.5;
      rout /= 1.5;
      slew_cnt--;
      wait(15, msec);
    }

    LDrive.spin(forward, lout, volt);
    RDrive.spin(forward, rout, volt);

    if ((fabs(leftPID[lpidIndex].objectPID.error) <= 5 &&
         fabs(rightPID[rpidIndex].objectPID.error) <= 5) ||
         timeout > t * 1000) {
      settle_cnt += 15;
      if (settle_cnt > move_settle_time || timeout > t * 1000) break;
    }
    else {
      settle_cnt = 0;
    }

    if (auton_state == INTERRUPT_MOVE) {
      leftPID[lpidIndex].objectPID.checkInterrupt(
        leftPID[lpidIndex].objectPID.error,
        rightPID[rpidIndex].objectPID.error);

      if (auton_state == AutonState::MOVING && !fired1) {
        fired1 = true;
        leftPID[lpidIndex].objectPID.setInterrupt(d, pt_b, cb_b);
      }
    }

    wait(15, msec);
    timeout += 15;
  }

  LDrive.resetPosition();
  RDrive.resetPosition();
  LDrive.stop(hold);
  RDrive.stop(hold);
}

// One callback version
void move_curve(double speed, double d, double t,
                double interruptionPt, std::function<void()> callback,
                int s) {
  // Set fresh every time so an interrupt that never fired cant leave it stuck
  auton_state = MOVING;
  LB.resetPosition();
  RB.resetPosition();

  double target_position = d * deg_per_in;
  double lout = 0, rout = 0, correction = 0;
  int timeout = 0, slew_cnt = s, settle_cnt = 0;

  setPID(d);
  leftPID[lpidIndex].objectPID.resetState();
  rightPID[rpidIndex].objectPID.resetState();
  leftPID[lpidIndex].objectPID.setInterrupt(d, interruptionPt, callback);

  while (1) {
    double avg_pos = (LB.position(degrees) + RB.position(degrees)) / 2.0;

    lout = leftPID[lpidIndex].objectPID.calculate(target_position, avg_pos);
    rout = rightPID[rpidIndex].objectPID.calculate(target_position, avg_pos);
    correction = headingPID.calculate(heading, inertial1.rotation());

    if      (lout > speed * 0.12)  lout = speed * 0.12;
    else if (lout < -speed * 0.12) lout = -speed * 0.12;
    if      (rout > speed * 0.12)  rout = speed * 0.12;
    else if (rout < -speed * 0.12) rout = -speed * 0.12;

    if (heading_flag) {
      if (correction > 0) rout -= 2 * correction;
      else                lout += 2 * correction;
    }

    if (slew_cnt > s - 1) {
      lout /= 2.3;
      rout /= 2.3;
      slew_cnt--;
      wait(15, msec);
    }
    else if (slew_cnt > 0) {
      lout /= 1.5;
      rout /= 1.5;
      slew_cnt--;
      wait(15, msec);
    }

    LDrive.spin(forward, lout, volt);
    RDrive.spin(forward, rout, volt);

    if ((fabs(leftPID[lpidIndex].objectPID.error) <= 5 &&
         fabs(rightPID[rpidIndex].objectPID.error) <= 5) ||
         timeout > t * 1000) {
      settle_cnt += 15;
      if (settle_cnt > move_settle_time || timeout > t * 1000) break;
    }
    else {
      settle_cnt = 0;
    }

    if (auton_state == INTERRUPT_MOVE) {
      leftPID[lpidIndex].objectPID.checkInterrupt(
        leftPID[lpidIndex].objectPID.error,
        rightPID[rpidIndex].objectPID.error);
    }

    wait(15, msec);
    timeout += 15;
  }

  LDrive.resetPosition();
  RDrive.resetPosition();
  LDrive.stop(hold);
  RDrive.stop(hold);
}

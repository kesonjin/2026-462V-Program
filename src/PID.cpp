#include "vex.h"

PID::PID(double kP, double kI, double kD, double integral_upper, double integral_lower) {
    defaultKP = KP = kP;
    defaultKI = KI = kI;
    defaultKD = KD = kD;
    defaultIntegralUpper = integralUpper = integral_upper;
    defaultIntegralLower = integralLower = integral_lower;
    previous_error = 0;
    error = 0;
    output = 0;
    integral = 0;
    derivative = 0;
}

// Integral resets when error is outside the lower to upper range
double PID::calculate(double target, double current) {
    error = target - current;
    derivative = error - previous_error;
    previous_error = error;
    integral = integral + error;

    if (fabs(error) < integralLower) integral = 0;
    if (fabs(error) > integralUpper) integral = 0;

    output = error * KP + integral * KI + derivative * KD;
    return output;
}

void PID::set(double kP, double kI, double kD) {
    KP = kP;
    KI = kI;
    KD = kD;
}

void PID::setAll(double kP, double kI, double kD, double integral_upper, double integral_lower) {
    KP = kP;
    KI = kI;
    KD = kD;
    integralUpper = integral_upper;
    integralLower = integral_lower;
}

void PID::resetConstants() {
    KP = defaultKP;
    KI = defaultKI;
    KD = defaultKD;
    integralUpper = defaultIntegralUpper;
    integralLower = defaultIntegralLower;
}

void PID::resetState() {
    integral = 0;
    previous_error = 0;
    error = 0;
}

// Arms an interrupt, callback runs once the robot is interruption_point_in into the motion
void PID::setInterrupt(double target, double interruption_point_in, std::function<void()> callback) {
    if (auton_state == MOVING) {
        auton_state = AutonState::INTERRUPT_MOVE;
    }
    else if (auton_state == TURNING) {
        auton_state = AutonState::INTERRUPT_TURN;
    }
    interruptionPt = (fabs(target) - interruption_point_in) * deg_per_in;
    interrupt_func = callback;
}

// Fires the callback when both sides are past the point, or either side if interruption_OR_flag is on
void PID::checkInterrupt(double curr_error1, double curr_error2) {
    if (!interruption_OR_flag) {
        if (fabs(curr_error1) <= interruptionPt && fabs(curr_error2) <= interruptionPt) {
            interrupt_func();
            if (auton_state == INTERRUPT_MOVE) {
                auton_state = AutonState::MOVING;
            }
            else if (auton_state == INTERRUPT_TURN) {
                auton_state = AutonState::TURNING;
            }
        }
    }
    else {
        if (fabs(curr_error1) <= interruptionPt || fabs(curr_error2) <= interruptionPt) {
            interrupt_func();
            if (auton_state == INTERRUPT_MOVE) {
                auton_state = AutonState::MOVING;
            }
            else if (auton_state == INTERRUPT_TURN) {
                auton_state = AutonState::TURNING;
            }
        }
    }
}

void PID::checkInterrupt(double curr_error) {
    checkInterrupt(curr_error, curr_error);
}
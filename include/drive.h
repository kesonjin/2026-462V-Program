#pragma once

#include <functional>
#include "PID.hpp"

// Units for everything here
// speed is max percent 0 to 100, d is inches, degrees are positive to the right
// t is timeout in seconds, s is how many loops of slew at the start
// interruptionPt is how far into the move the callback fires, inches for moves

void reset_heading();
PID* getTurnPID(double degrees);
void setPID(double input);

void move(double speed, double d, double t, int s = 5);
void turn(double speed, double input_rotation, double t, int s = 3);

void move_interrupt(double speed, double d, double t, double interruptionPt, std::function<void()> callback, int s = 5);
void move_interrupt(double speed, double d, double t, double interruptionPt1, std::function<void()> callback1,
                    double interruptionPt2, std::function<void()> callback2, int s = 5);
void turn_interrupt(double speed, double input_rotation, double t, double interruptionPt, std::function<void()> callback, int s = 3);

void move_curve(double speed, double d, double t, double interruptionPt, std::function<void()> callback, int s = 3);
void move_curve(double speed, double d, double t, double interruptionPt1, std::function<void()> callback1,
                double interruptionPt2, std::function<void()> callback2, int s = 3);

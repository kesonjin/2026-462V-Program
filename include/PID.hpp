#pragma once
#include <functional>

class PID {
public:
    double KP;
    double KI;
    double KD;
    double integralUpper;
    double integralLower;
    double defaultKP;
    double defaultKI;
    double defaultKD;
    double defaultIntegralUpper;
    double defaultIntegralLower;
    double previous_error;
    double error;
    double output;
    double derivative = 0;
    double integral = 0;
    double interruptionPt = 0;
    std::function<void()> interrupt_func;
    PID(double kP, double kI, double kD, double integral_upper, double integral_lower);
    double calculate(double target, double current);
    void set(double kP, double kI, double kD);
    void setAll(double kP, double kI, double kD, double integral_upper, double integral_lower);
    void resetConstants();
    void resetState();
    void setInterrupt(double target, double interruption_point_in, std::function<void()> callback);
    void checkInterrupt(double curr_error, double curr_value);
    void checkInterrupt(double curr_error);

    void setKP(double v);
    void setKI(double v);
    void setKD(double v);
    void setIntegralUpper(double v);
    void setIntegralLower(double v);
};
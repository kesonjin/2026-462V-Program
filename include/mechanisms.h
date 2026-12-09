#pragma once

// Intake
void intakePct(double speed);
void intake();
void outtakePct(double speed);
void outtake();
void notake();
void unjam();

// Pneumatics, these all toggle
void doinker();
void wing();
void descore();

// TS pistons
void TSblock();
void TSlong();
void TStop();

// Combos
void notakeandblock();
void intakeandblock();

// Driver macros
void scoreLow();
void returnBlocks();

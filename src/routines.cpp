#include "vex.h"

// All the auton routines, pick which one runs in autonomous() in main.cpp
// L and R are which side of the field it starts on
// move(speed, inches, timeout sec) and turn(speed, degrees, timeout sec), see drive.cpp

void L43() {
  heading_flag = true;
  move_settle_time = 200;
  turn_settle_time = 100;

  wing();
  doinker();
  intake();
  move(100,30,1.1);
  turn(100,-90,0.8);
  move(45,17,0.6);
  LDrive.spin(forward,4.5,volt);
  RDrive.spin(forward,4.5,volt);
  wait(200,msec);

  move_interrupt(100,-27,0.55,1.5,notake);
  intake();
  LDrive.spin(reverse,3,volt);
  RDrive.spin(reverse,3,volt);
  TSlong();
  wait(1000,msec);
  doinker();

  getTurnPID(104)->setAll(0.6, 0, 4.5, 0, 0);
  turn(100,-104,1.3); // TIMEOUT THIS
  TSblock();
  getTurnPID(104)->resetConstants();

  intake();
  heading -= 6;
  move_interrupt(100,15.5,0.8,5,doinker);
  doinker();
  turn_interrupt(100,150,0.7,20,notake);
  move_interrupt(100,-21,0.8,14,intake,17,TStop);
  LDrive.spin(reverse,1.5,volt);
  RDrive.spin(reverse,1.5,volt);
  TStop();
  wait(700,msec);
  TSlong();
  notake();

}

void R43() {
  heading_flag = true;
  move_settle_time = 200;
  turn_settle_time = 100;

  wing();
  doinker();
  intake();
  move(100,29.75,1.1);
  turn(100,90,0.8);
  move(45,17,0.6);
  LDrive.spin(forward,4.5,volt);
  RDrive.spin(forward,4.5,volt);
  wait(200,msec);

  move_interrupt(100,-27,0.55,1.5,notake);
  intake();
  LDrive.spin(reverse,3,volt);
  RDrive.spin(reverse,3,volt);
  TSlong();
  wait(1000,msec);
  doinker();

  getTurnPID(100)->setAll(0.6, 0, 4.5, 0, 0);
  turn(100,100,1.3); // TIMEOUT THIS
  TSblock();
  getTurnPID(100)->resetConstants();

  intake();
  move_interrupt(100,16,0.8,5,doinker);
  doinker();
  turn_interrupt(100,35,0.67,20,notake);
  move_interrupt(100,11.3,0.7,10,[](){outtakePct(70);});
  wait(700,msec);

  move(100,-29.5,0.98);
  turn(100,-133,0.67);
  wing();
  notake();
  move(50,-26,1.1);
}

void R45() {
  heading_flag = true;
  move_settle_time = 200;
  turn_settle_time = 100;

  wing();
  doinker();
  intake();
  move(100,29.5,1.1);
  turn(100,90,0.8);
  move(50,17,0.56);
  LDrive.spin(forward,4.5,volt);
  RDrive.spin(forward,4.5,volt);
  wait(190,msec);

  move_interrupt(100,-27,0.55,3,notake);
  intake();
  LDrive.spin(reverse,3,volt);
  RDrive.spin(reverse,3,volt);
  TSlong();
  heading -= 2;
  wait(950,msec);
  doinker();

  getTurnPID(102)->set(0.4, 0, 4.2);
  turn(100,102,1.5); // TIMEOUT THIS
  TSblock();
  getTurnPID(102)->resetConstants();

  intake();
  headingPID.set(0.17,0,0);
  heading += 6;
  move_interrupt(100,15.5,0.8,5,doinker);
  headingPID.resetConstants();
  turn_interrupt(100,111,0.8,30,doinker);
  notake();
  headingPID.set(0,0,0);
  heading += 48;
  move_interrupt(100,29,1,0.1,[](){ headingPID.set(0.08,0,0); }, 16,doinker);

  headingPID.set(0.2,0,0);
  heading -= 1;
  move_interrupt(70,-26.7,1.05,
    2,intake);
  headingPID.resetConstants(); 

  turn_interrupt(100,-123.5,1,20,doinker);
  notake();
  heading_flag = false;
  move(100,12.5,0.5);
  LDrive.spin(forward,5,volt);
  RDrive.spin(forward,5,volt);
  wait(400,msec);
  reset_heading();
  wait(50,msec);
  heading_flag = true;

  move_interrupt(80,-5.3,0.8,4,outtake);
  wait(150,msec);
  intake();
  wait(500,msec);
  outtakePct(80);
  wait(600,msec);
  outtakePct(70);
  wait(700,msec);
  move_interrupt(100,7,1,2,notake);
}

void L4BALL() {
  heading_flag = true;
  move_settle_time = 200;
  turn_settle_time = 100;

  doinker();
  intake();
  move(100,30,0.95);
  turn(100,-90,0.65);
  move(45,17,0.6);
  LDrive.spin(forward,4.5,volt);
  RDrive.spin(forward,4.5,volt);
  wait(210,msec);

  move_interrupt(100,-27,0.55,1.5,notake);
  intake();
  LDrive.spin(reverse,3,volt);
  RDrive.spin(reverse,3,volt);
  TSlong();
  wait(970,msec);
  doinker();

  getTurnPID(40)->set(0.315,0,3);
  turn(100,40,0.52);
  getTurnPID(40)->resetConstants();

  heading -= 33;
  headingPID.set(0,0,0);
  move_curve(80, 14, 0.58,
    1, [](){ headingPID.setAll(0.07, 0, 0.12, 10, 4); },
    2.6, [](){ headingPID.setAll(0.1, 0, 0.19, 10, 4); });
  headingPID.resetConstants();
  heading += 2;
  notake();
  move(90,-31,1.3);
}

void R4BALL() {
  heading_flag = true;
  move_settle_time = 200;
  turn_settle_time = 100;

  doinker();
  intake();
  move(100,29.7,0.95);
  turn(100,90,0.65);
  move(45,17,0.6);
  LDrive.spin(forward,4.5,volt);
  RDrive.spin(forward,4.5,volt);
  wait(210,msec);

  move_interrupt(100,-27,0.55,1.5,notake);
  intake();
  LDrive.spin(reverse,3,volt);
  RDrive.spin(reverse,3,volt);
  TSlong();
  wait(970,msec);
  doinker();

  getTurnPID(40)->set(0.315,0,3);
  turn(100,40,0.52);
  getTurnPID(40)->resetConstants();

  heading -= 33;
  headingPID.set(0,0,0);
  move_curve(80, 14, 0.58,
    1, [](){ headingPID.setAll(0.07, 0, 0.12, 10, 4); },
    2.6, [](){ headingPID.setAll(0.1, 0, 0.19, 10, 4); });
  headingPID.resetConstants();
  heading += 2;
  notake();
  move(90,-31,1.3);
}

void counterSAWP() {
  heading_flag = true;
  move_settle_time = 200;
  turn_settle_time = 100;

  wing();
  doinker();
  intake();
  move(100,29.5,1.1);
  turn(100,90,0.8);
  move(50,17,0.56);
  LDrive.spin(forward,4.5,volt);
  RDrive.spin(forward,4.5,volt);
  wait(190,msec);

  move_interrupt(100,-27,0.55,3,notake);
  intake();
  LDrive.spin(reverse,3,volt);
  RDrive.spin(reverse,3,volt);
  TSlong();
  heading -= 2;
  wait(950,msec);
  doinker();

  getTurnPID(96)->set(0.4, 0, 4.2);
  turn(100,96,1.5); // TIMEOUT THIS
  TSblock();
  getTurnPID(96)->resetConstants();

  heading -= 2;
  move_interrupt(100,60,1.4,53,doinker,57,notake);
  headingPID.resetConstants();

  headingPID.set(0.13,0,0);
  heading -= 48;
  move(100,34,1);
  turn(100,-38,0.7);
  headingPID.resetConstants();

  intake();
  move_interrupt(100,-10,0.7,2,TSlong);
  LDrive.spin(reverse,3,volt);
  RDrive.spin(reverse,3,volt);
  wait(200,msec);
  outtake();
  wait(100,msec);
  intake();
  wait(800,msec);
  reset_heading();
  wait(200,msec);
  outtake();

  move_interrupt(50,31,1.2,
    5,TSblock,6,intake);
  LDrive.spin(forward,4.5,volt);
  RDrive.spin(forward,4.5,volt);
  wait(200,msec);

  headingPID.setAll(0.5,0.02,1.6,10,3);
  heading += 57;
  move_interrupt(45,-65,1.6,60,[](){headingPID.set(0,0,0);});
  LDrive.spin(reverse,4,volt);
  RDrive.spin(reverse,4,volt);
  TStop();
  wait(400,msec);
  doinker();
  wait(100000,msec);
}

void onlymove() {
  heading = 0.0;
  move(100,3,1);
}

// Scratch routine for testing stuff
void freetest() {
  std::cout << std::endl << std::endl << std::endl << "AUTO START ___________________________________________" << std::endl << std::endl;

  heading_flag = true;

  getTurnPID(40)->set(0.315,0,3);
  turn(100,40,0.58);
  getTurnPID(40)->resetConstants();

  heading -= 33;
  headingPID.set(0,0,0);
  move_curve(80, 14, 0.6,
    1, [](){ headingPID.setAll(0.07, 0, 0.12, 10, 4); },
    2.6, [](){ headingPID.setAll(0.1, 0, 0.19, 10, 4); });
  headingPID.resetConstants();
  heading += 2;
  move(100,-31,1.3);
}

// Didn't run skills at worlds
void skillssafe() {}

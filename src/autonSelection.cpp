// Brain auton selector, unused right now
// Its all commented out and pre_auton doesnt call it, autonomous() in main.cpp picks the auton instead
// To bring it back uncomment this and the selector block in pre_auton, then set isBrainAutonSelecting in global.hpp
// slot6 and slot7 in global.hpp are empty so give them a function first or itll crash if you pick them

// #include <vex.h>
// #include <global.hpp>
// #include <robot-config.h>
// #include <auton.h>
// #include <autonSelection.h>

// Screen currentScreen = MAIN;
// Category selectedCat = CAT_NONE;
// int selectedSlot = 0;
// int confirmationCnt = 0;
// int screenFillCnt = 0;

// struct SubOption {
//   std::string name;
//   int slotIndex;
// };

// SubOption leftOptions[]  = { {"L43", 0}, {"L4BALL", 3}, {"slot3", 5} };
// SubOption rightOptions[] = { {"R43", 1}, {"R4BALL", 4}, {"R45", 6} };

// SubOption* getOptions() {
//   return selectedCat == CAT_LEFT ? leftOptions : rightOptions;
// }

// const vex::color BLACK = vex::color(0, 0, 0);
// const vex::color WHITE = vex::color(255, 255, 255);
// const vex::color RED   = vex::color(200, 30, 0);
// const vex::color GOLD  = vex::color(230, 170, 0);
// const vex::color DKRED = vex::color(150, 10, 0);

// /*----------------------------------------------------------------------------*/

// void drawMain() {
//   brain1.Screen.clearScreen();
//   brain1.Screen.setPenWidth(2);

//   // TOP LEFT
//   brain1.Screen.setFillColor(RED);
//   brain1.Screen.setPenColor(BLACK);
//   brain1.Screen.drawRectangle(0, 0, 240, 120);
//   brain1.Screen.setFont(vex::fontType::mono20);
//   brain1.Screen.printAt(95, 65, "LEFT");

//   // TOP RIGHT
//   brain1.Screen.setFillColor(BLACK);
//   brain1.Screen.setPenColor(BLACK);
//   brain1.Screen.drawRectangle(240, 0, 240, 120);
//   brain1.Screen.setPenColor(RED);
//   brain1.Screen.printAt(335, 65, "RIGHT");

//   // BOTTOM LEFT
//   brain1.Screen.setFillColor(BLACK);
//   brain1.Screen.setPenColor(BLACK);
//   brain1.Screen.drawRectangle(0, 120, 240, 120);
//   brain1.Screen.setPenColor(RED);
//   brain1.Screen.printAt(100, 185, "SAWP");

//   // BOTTOM RIGHT
//   brain1.Screen.setFillColor(RED);
//   brain1.Screen.setPenColor(BLACK);
//   brain1.Screen.drawRectangle(240, 120, 240, 120);
//   brain1.Screen.printAt(325, 185, "SKILLS");

//   // Dividing lines - stop at badge edges
//   const int bx = 140, by = 80, bw = 200, bh = 70;
//   // top
//   brain1.Screen.setPenColor(GOLD);
//   brain1.Screen.drawLine(239, 0, 239, by);
//   brain1.Screen.setPenColor(RED);
//   brain1.Screen.drawLine(241, 0, 241, by);
//   // bottom
//   brain1.Screen.setPenColor(RED);
//   brain1.Screen.drawLine(239, by+bh, 239, 240);
//   brain1.Screen.setPenColor(GOLD);
//   brain1.Screen.drawLine(241, by+bh, 241, 240);
//   // left
//   brain1.Screen.setPenColor(GOLD);
//   brain1.Screen.drawLine(0, 119, bx, 119);
//   brain1.Screen.setPenColor(RED);
//   brain1.Screen.drawLine(0, 121, bx, 121);
//   // right
//   brain1.Screen.setPenColor(RED);
//   brain1.Screen.drawLine(bx+bw, 119, 480, 119);
//   brain1.Screen.setPenColor(GOLD);
//   brain1.Screen.drawLine(bx+bw, 121, 480, 121);

//   // Center rectangle fill
//   brain1.Screen.setFillColor(BLACK);
//   brain1.Screen.setPenColor(BLACK);
//   brain1.Screen.drawRectangle(bx, by, bw, bh);

//   // Border lines
//   brain1.Screen.setPenWidth(2);
//   brain1.Screen.setPenColor(GOLD);
//   brain1.Screen.drawLine(bx, by, 240, by);
//   brain1.Screen.setPenColor(RED);
//   brain1.Screen.drawLine(240, by, bx+bw, by);

//   brain1.Screen.setPenColor(RED);
//   brain1.Screen.drawLine(bx, by+bh, 240, by+bh);
//   brain1.Screen.setPenColor(GOLD);
//   brain1.Screen.drawLine(240, by+bh, bx+bw, by+bh);

//   brain1.Screen.setPenColor(GOLD);
//   brain1.Screen.drawLine(bx, by, bx, 120);
//   brain1.Screen.setPenColor(RED);
//   brain1.Screen.drawLine(bx, 120, bx, by+bh);

//   brain1.Screen.setPenColor(RED);
//   brain1.Screen.drawLine(bx+bw, by, bx+bw, 120);
//   brain1.Screen.setPenColor(GOLD);
//   brain1.Screen.drawLine(bx+bw, 120, bx+bw, by+bh);

//   // Center text
//   brain1.Screen.setFont(vex::fontType::prop20);
//   brain1.Screen.setPenColor(RED);
//   brain1.Screen.printAt(182, 123, "462V AUTOS");
// }

// void drawSub() {
//   brain1.Screen.clearScreen();
//   SubOption* opts = getOptions();
//   std::string title = (selectedCat == CAT_LEFT) ? "LEFT" : "RIGHT";

//   brain1.Screen.setFillColor(RED);
//   brain1.Screen.setPenColor(GOLD);
//   brain1.Screen.drawRectangle(0, 0, 480, 50);
//   brain1.Screen.setFont(vex::fontType::mono20);
//   brain1.Screen.setCursor(1, 18);
//   brain1.Screen.print("%s — select auton", title.c_str());

//   vex::color rows[3] = { vex::color(40,5,5), vex::color(55,8,8), vex::color(70,10,10) };
//   for (int i = 0; i < 3; i++) {
//     brain1.Screen.setFillColor(rows[i]);
//     brain1.Screen.drawRectangle(0, 50 + i*60, 380, 60);
//     brain1.Screen.setCursor(3 + i*3, 6);
//     brain1.Screen.print(opts[i].name.c_str());
//   }

//   brain1.Screen.setFillColor(BLACK);
//   brain1.Screen.drawRectangle(380, 50, 100, 180);
//   brain1.Screen.setCursor(5, 52);
//   brain1.Screen.print("BACK");
// }

// void drawConfirm() {
//   brain1.Screen.clearScreen();
//   std::string name = slots[selectedSlot].name;

//   brain1.Screen.setFillColor(BLACK);
//   brain1.Screen.setPenColor(BLACK);
//   brain1.Screen.drawRectangle(0, 0, 480, 240);

//   brain1.Screen.setFont(vex::fontType::prop40);
//   brain1.Screen.setPenColor(WHITE);
//   brain1.Screen.printAt(20, 80, name.c_str());

//   brain1.Screen.setFont(vex::fontType::mono20);
//   brain1.Screen.setPenColor(GOLD);
//   brain1.Screen.printAt(20, 130, "Hold to confirm");

//   brain1.Screen.setFillColor(RED);
//   brain1.Screen.setPenColor(GOLD);
//   brain1.Screen.drawRectangle(0, 150, 380, 90);
//   brain1.Screen.setFillColor(RED);
//   brain1.Screen.setPenColor(GOLD);
//   brain1.Screen.setCursor(9, 16);
//   brain1.Screen.print("CONFIRM");

//   brain1.Screen.setFillColor(BLACK);
//   brain1.Screen.setPenColor(GOLD);
//   brain1.Screen.drawRectangle(380, 150, 100, 90);
//   brain1.Screen.setFillColor(BLACK);
//   brain1.Screen.setPenColor(RED);
//   brain1.Screen.setCursor(9, 40);
//   brain1.Screen.print("BACK");
// }

// void drawProgressBar() {
// 	// Confirm Progress bar
//   if (confirmationCnt > 0) {
//     int barWidth = (int)(380.0 * confirmationCnt / 500.0);
//     brain1.Screen.setFillColor(GOLD);
//     brain1.Screen.setPenColor(GOLD);
//     brain1.Screen.drawRectangle(0, 150, barWidth, 999);
//   }
// }

// void drawScreenFill() {
//   if (screenFillCnt > 0) {
// 		// Background
//     int fillHeight = (int)(240.0 * screenFillCnt / 500.0);
//     brain1.Screen.setFillColor(RED);
//     brain1.Screen.setPenColor(RED);
//     brain1.Screen.drawRectangle(0, 0, 480, fillHeight);

// 		int dividerHeight = (int)(240.0 * screenFillCnt / 500.0);
// 		// Divider
// 		brain1.Screen.setFillColor(BLACK);
// 		brain1.Screen.setPenColor(BLACK);
// 		// brain1.Screen.drawRectangle(238, 0, 4, dividerHeight);
// 		brain1.Screen.setFillColor(GOLD);
// 		brain1.Screen.setPenColor(GOLD);
// 		brain1.Screen.drawRectangle(234, 0, 4, dividerHeight);
// 		brain1.Screen.drawRectangle(242, 0, 4, dividerHeight);
//   }
// }

// void drawConfirmed() {
//   while (screenFillCnt < 500) {
//     screenFillCnt += 20;
//     drawScreenFill();
//     wait(20, msec);
//   }

//   brain1.Screen.clearScreen();

//   brain1.Screen.setFillColor(RED);
//   brain1.Screen.setPenColor(RED);
//   brain1.Screen.drawRectangle(0, 0, 480, 240);

// 	// Divider
//   brain1.Screen.setFillColor(BLACK);
//   brain1.Screen.setPenColor(BLACK);
//   brain1.Screen.drawRectangle(238, 0, 4, 240);
//   brain1.Screen.setFillColor(GOLD);
//   brain1.Screen.setPenColor(GOLD);
//   brain1.Screen.drawRectangle(234, 0, 4, 240);
//   brain1.Screen.drawRectangle(242, 0, 4, 240);

//   // HARVARD WESTLAKE
//   brain1.Screen.setFillColor(RED);
//   brain1.Screen.setFont(vex::fontType::prop40);
//   brain1.Screen.setPenColor(WHITE);
//   brain1.Screen.printAt(18, 100, "HARVARD");
//   brain1.Screen.setPenColor(WHITE);
//   brain1.Screen.printAt(18, 150, "WESTLAKE");

//   // 462V
//   brain1.Screen.setFillColor(RED);
//   brain1.Screen.setFont(vex::fontType::mono60);
//   brain1.Screen.setPenColor(BLACK);
//   brain1.Screen.printAt(258, 95, "462V");

//   // Gold underline
//   brain1.Screen.setFillColor(GOLD);
//   brain1.Screen.setPenColor(GOLD);
//   brain1.Screen.drawRectangle(258, 100, 200, 3);

//   // Auton name
//   brain1.Screen.setFillColor(RED);
//   brain1.Screen.setFont(vex::fontType::mono20);
//   brain1.Screen.setPenColor(GOLD);
//   brain1.Screen.printAt(258, 150, slots[selectedSlot].name.c_str());

//   // CONFIRMED
//   brain1.Screen.setFillColor(RED);
//   brain1.Screen.setFont(vex::fontType::mono20);
//   brain1.Screen.setPenColor(GOLD);
//   brain1.Screen.printAt(258, 185, ">> CONFIRMED <<");
// }

// /*----------------------------------------------------------------------------*/

// void handleMainTouch(int x, int y) {
//   if (x < 240 && y < 120) {
//     selectedCat = CAT_LEFT;
//     currentScreen = SUB;
//     drawSub();
//   }
//   else if (x >= 240 && y < 120) {
//     selectedCat = CAT_RIGHT;
//     currentScreen = SUB;
//     drawSub();
//   }
//   else if (x < 240 && y >= 120) {
//     selectedCat = CAT_SAWP;
//     selectedSlot = 2;
//     current = selectedSlot + 1;
//     currentScreen = CONFIRM;
//     drawConfirm();
//   }
//   else {
//     selectedCat = CAT_ONLYMOVE;
//     selectedSlot = 7;
//     current = selectedSlot + 1;
//     currentScreen = CONFIRM;
//     drawConfirm();
//   }
// }

// void handleSubTouch(int x, int y) {
//   SubOption* opts = getOptions();

//   if (x >= 380 && y >= 50) {
//     currentScreen = MAIN;
//     drawMain();
//     return;
//   }

//   for (int i = 0; i < 3; i++) {
//     if (y >= 50 + i*60 && y < 110 + i*60 && x < 380) {
//       selectedSlot = opts[i].slotIndex;
//       current = selectedSlot + 1;
//       currentScreen = CONFIRM;
//       drawConfirm();
//       return;
//     }
//   }
// }

// void handleConfirmTouch(int x, int y) {
//   if (y >= 150) {
//     if (x >= 380) {
//       if (selectedCat == CAT_LEFT || selectedCat == CAT_RIGHT) {
//         currentScreen = SUB;
//         drawSub();
//       } else {
//         currentScreen = MAIN;
//         drawMain();
//       }
//       finish_select = false;
//       confirmationCnt = 0;
//       return;
//     }
//     if (x < 380) {
//       while (brain1.Screen.pressing()) {
//         confirmationCnt += 10;
//         drawProgressBar();
//         if (confirmationCnt >= 500) {
//           finish_select = true;
//           screenFillCnt = 0;
//           drawConfirmed();
//           return;
//         }
//         wait(20, msec);
//       }
//       confirmationCnt = 0;
//       drawConfirm();
//     }
//   }
// }

// void checkForTouch() {
//   if (!brain1.Screen.pressing()) return;
//   int x = brain1.Screen.xPosition();
//   int y = brain1.Screen.yPosition();
//   wait(50, msec);

//   switch (currentScreen) {
//     case MAIN:
//       while (brain1.Screen.pressing()) wait(10, msec);
//       handleMainTouch(x, y);
//       break;
//     case SUB:
//       while (brain1.Screen.pressing()) wait(10, msec);
//       handleSubTouch(x, y);
//       break;
//     case CONFIRM:
//       if (y >= 150 && x >= 380) {
//         while (brain1.Screen.pressing()) wait(10, msec); // back button — debounce
//         handleConfirmTouch(x, y);
//       } else {
//         handleConfirmTouch(x, y); // confirm button — hold, no debounce
//       }
//       break;
//   }
// }

// void initBrainSelector() {
//   drawMain();
//   while (!finish_select) {
//     checkForTouch();
//     wait(20, msec);
//   }
// }

// /*------------------------------------------------------------------------------------*/
// // CONTROLLER SELECTION
// /*------------------------------------------------------------------------------------*/

// int currMainOption = 0; // preseves 
// int currSubOption = 0; // resets to 0 when screen is not sub

// controller leftButton = &controller1.ButtonL2;
// controller rightButton = &controller1.ButtonL2;
// controller confirmButton = &controller1.ButtonL2;
// controller backButton = &controller1.ButtonL2;

// void printMain() {
//   /*
//   Print as shown:
  
//   if currMainOption = 0:
//   LEFT <     SAWP
//   RIGHT      ONLYMOVE

//   if currMainOption = 1:
//   LEFT       SAWP 
//   RIGHT <    ONLYMOVE

//   if currMainOption = 2:
//   LEFT       SAWP <
//   RIGHT      ONLYMOVE
  
//   if currMainOption = 3:
//   LEFT       SAWP 
//   RIGHT      ONLYMOVE <

//   */
// }

// void printSub() {
//   switch (selectedCat) {
//     case CAT_LEFT:
//       // print as done in brain selector
//       break;
//     case CAT_RIGHT:
//       // print as done in brain selector
//       break;
//   }
// }

// void printConfirm() {

// }

// void printProgressBar() {

// }

// void printConfirmed() {

// }

// void cycleOptionLeft() {
//   switch (selectedCat) {
//     case CAT_NONE:
//       if (currMainOption < 3); // 4 MAIN OPTIONS (index)
//       currMainOption++;
//       break;
//     case CAT_LEFT || CAT_RIGHT: 
//       if (currSubOption < 2) // 3 SUB OPTIONS (index)
//       currSubOption++;
//       break;
//   }
// }

// void cycleOptionRight() {
//   switch (selectedCat) {
//     case CAT_NONE:
//       if (currMainOption > 0)
//       currMainOption--;
//       break;
//     case CAT_LEFT || CAT_RIGHT:
//       if (currMainOption > 0)
//       currSubOption--;
//       break;
//   }
// }

// void confirmOption() {
//   switch (currentScreen) {
//     case MAIN:
//       currentScreen = SUB;
//       switch (currMainOption) {
//         case 0:
//           selectedCat = CAT_LEFT;
//           printSub();
//           break;
//         case 1:
//           selectedCat = CAT_RIGHT;
//           printSub();
//           break;
//         case 2:
//           selectedCat = CAT_SAWP;
//           currentScreen = CONFIRM;
//           printConfirm();
//           break;
//         case 3:
//           selectedCat = CAT_ONLYMOVE;
//           currentScreen = CONFIRM;
//           printConfirm();
//           break;
//       }
//       break;
//     case SUB:
//       currentScreen = CONFIRM;
      
//     case CONFIRM:
//       while (confirmButton.pressing()) {
//         confirmationCnt += 10;
//         printProgressBar();
//         if (confirmationCnt >= 500) {
//           finish_select = true;
//           printConfirmed();
//           return;
//         }
//         wait(20, msec);
//       }
//       confirmationCnt = 0;
//       drawConfirm();
//       return; // avoid debounce
//   }
//   while (confirmButton.pressing()) wait(10, msec); // debounce
// }

// void backOption() {
  
// }

// void checkForInput() {
//   if (leftButton.pressing())    { cycleOptionLeft();   while (leftButton.pressing()) wait(10, msec); }
//   if (rightButton.pressing())   { cycleOptionRight();  while (rightButton.pressing()) wait(10, msec); }
//   if (confirmButton.pressing())   confirmOption();     // no debounce if finalizing
//   if (backButton.pressing())    { backOption();        while (backButton.pressing()) wait(10, msec); }
// }

// void initControllerSelector() {
//   printMain();
//   while (!finish_select) {
//     checkForInput();
//     wait(20, msec);
//   }
// }
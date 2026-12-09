#pragma once

// Template
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Additions
#include <cmath>
#include <iostream>
#include <string>
#include <functional>

// VEX SDK
#include "v5.h"
#include "v5_vcs.h"

// Project Files
#include "PID.hpp"
#include "global.hpp"
#include "robot-config.h"
#include "drive.h"
#include "mechanisms.h"
#include "routines.h"
#include "autonSelection.h"
#include "odometry.h"

#define waitUntil(condition)                                                   \
  do {                                                                         \
    wait(5, msec);                                                             \
  } while (!(condition))

#define repeat(iterations)                                                     \
  for (int iterator = 0; iterator < iterations; iterator++)
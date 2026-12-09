// WIP, this doesnt work yet and the thread isnt started in main
// Known problems
//   c b and theta never get updated so dtheta is always 0 and radius divides by 0
//   inertial heading is in degrees but sin and cos want radians
//   dx gets overwritten before dy uses it
// Nothing reads odom_x or odom_y so its safe to leave off

#include <vex.h>
#include <odometry.h>
#include <global.hpp>
#include <robot-config.h>
using namespace vex;

void track() {
    while (1) {
        l = LDrive.position(deg);
        r = RDrive.position(deg);

        dc = c - prev_c;
        db = b - prev_b;
        dtheta = theta - prev_theta;
        dl = l - prev_l;
        dr = r - prev_r;
        
        radius = dc / dtheta;

        if (dl < dr) {
            dy = sin(dtheta) * radius;
            dx = cos(dtheta) * radius - radius;
        }
        else {
            dy = sin(-dtheta) * radius;
            dx = cos(-dtheta) * radius - radius;
        }

        dx = dx * cos(-inertial1.heading()) - dy * sin(-inertial1.heading());
        dy = dx * sin(-inertial1.heading()) + dy * cos(-inertial1.heading());
        
        odom_x += dx;
        odom_y += dy;

        prev_c = c;
        prev_b = b;
        prev_theta = theta;
        
        wait(10,msec);
    }
}
#include "physics_engine.h"

#include <GLUT/glut.h>

#include <cstdlib>
#include <cmath>

using namespace std;

void keyboard(unsigned char key, int, int) {
    switch (key) {
        case 27:
        case 'q':
        case 'Q':
            exit(0);
        case ' ':
            paused = !paused;
            break;
        case 'r':
        case 'R':
            resetSimulation();
            break;
        case 'g':
        case 'G':
            gravity = clampDouble(gravity + 40.0, 0.0, 1600.0);
            break;
        case 'f':
        case 'F':
            gravity = clampDouble(gravity - 40.0, 0.0, 1600.0);
            break;
        case 'b':
        case 'B':
            restitution = clampDouble(restitution + 0.04, 0.05, 1.08);
            break;
        case 'n':
        case 'N':
            restitution = clampDouble(restitution - 0.04, 0.05, 1.08);
            break;
        case '+':
        case '=':
            friction = clampDouble(friction + 0.005, 0.90, 1.0);
            break;
        case '-':
        case '_':
            friction = clampDouble(friction - 0.005, 0.90, 1.0);
            break;
    }
}

void mouse(int button, int state, int x, int y) {
    if(button != GLUT_LEFT_BUTTON) {
        return;
    }

    Vec2 world = screenToWorld(x, y);
    double distance = hypot(world.x - ball.position.x, world.y - ball.position.y);

    if(state == GLUT_DOWN && distance <= ball.radius * 1.7) {
        dragging = true;
        dragStart = ball.position;
        dragCurrent = world;
        ball.velocity = {0.0, 0.0};
    }
    else if(state == GLUT_UP && dragging) {
        dragging = false;
        ball.velocity = {
            (dragCurrent.x - dragStart.x) * launchScale,
            (dragCurrent.y - dragStart.y) * launchScale
        };
        trail.clear();
    }
}

void motion(int x, int y) {
    if(!dragging) {
        return;
    }
    dragCurrent = screenToWorld(x, y);
}
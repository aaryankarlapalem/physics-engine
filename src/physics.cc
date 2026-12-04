#define GL_SILENCE_DEPRECATION

#include "physics_engine.h"

#include <algorithm>
#include <cmath>
#include <GLUT/glut.h>

using namespace std;

const int kInitialWidth = 1000;
const int kInitialHeight = 700;
const double kDt = 1.0 / 60.0;

double clampDouble(double value, double low, double high) {
    return max(low, min(value, high));
}

Vec2 screenToWorld(int x, int y) {
    return {static_cast<double>(x), static_cast<double>(windowHeight - y)};
}

void resetSimulation() {
    ball.position = {windowWidth * 0.23, windowHeight * 0.72};
    ball.velocity = {290.0, -35.0};
    ball.radius = 28.0;
    ball.mass = 1.0;
    trail.clear();
}

void integratePhysics() {
    ball.velocity.y -= gravity * kDt;
    ball.position.x += ball.velocity.x * kDt;
    ball.position.y += ball.velocity.y * kDt;

    if(ball.position.y - ball.radius < 0.0) {
        ball.position.y = ball.radius;
        ball.velocity.y = fabs(ball.velocity.y) * restitution;
        ball.velocity.x *= friction;
    }

    if(ball.position.y + ball.radius > windowHeight) {
        ball.position.y = windowHeight - ball.radius;
        ball.velocity.y = -fabs(ball.velocity.y) * restitution;
    }

    if(ball.position.x - ball.radius < 0.0) {
        ball.position.x = ball.radius;
        ball.velocity.x = fabs(ball.velocity.x) * restitution;
    }

    if(ball.position.x + ball.radius > windowWidth) {
        ball.position.x = windowWidth - ball.radius;
        ball.velocity.x = -fabs(ball.velocity.x) * restitution;
    }

    trail.push_back(ball.position);
    if(trail.size() > 220) {
        trail.erase(trail.begin());
    }
}

void update(int) {
    if(!paused && !dragging) {
        integratePhysics();
    }

    glutPostRedisplay();
    glutTimerFunc(16, update, 0);
}

void reshape(int width, int height) {
    windowWidth = max(width, 360);
    windowHeight = max(height, 300);
    glViewport(0, 0, width, height);

    ball.position.x = clampDouble(ball.position.x, ball.radius, windowWidth - ball.radius);
    ball.position.y = clampDouble(ball.position.y, ball.radius, windowHeight - ball.radius);
}
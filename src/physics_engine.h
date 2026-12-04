#pragma once

#include <vector>

struct Vec2 {
    double x = 0.0;
    double y = 0.0;
};

struct Ball {
    Vec2 position;
    Vec2 velocity;
    double radius = 28.0;
    double mass = 1.0;
};

extern const int kInitialWidth;
extern const int kInitialHeight;
extern const double kDt;

extern int windowWidth;
extern int windowHeight;
extern Ball ball;
extern std::vector<Vec2> trail;

extern bool paused;
extern bool dragging;
extern Vec2 dragStart;
extern Vec2 dragCurrent;

extern double gravity;
extern double restitution;
extern double friction;
extern double launchScale;

double clampDouble(double value, double low, double high);
Vec2 screenToWorld(int x, int y);

void resetSimulation();
void integratePhysics();
void drawScene();
void update(int);
void reshape(int width, int height);
void keyboard(unsigned char key, int x, int y);
void mouse(int button, int state, int x, int y);
void motion(int x, int y);
#define GL_SILENCE_DEPRECATION

#include "physics_engine.h"

#include <GLUT/glut.h>

using namespace std;

int windowWidth = kInitialWidth;
int windowHeight = kInitialHeight;
Ball ball;
vector<Vec2> trail;

bool paused = false;
bool dragging = false;
Vec2 dragStart;
Vec2 dragCurrent;

double gravity = 520.0;
double restitution = 0.82;
double friction = 0.985;
double launchScale = 3.2;

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA);
    glutInitWindowSize(kInitialWidth, kInitialHeight);
    glutCreateWindow("C++ Physics Playground");

    resetSimulation();

    glutDisplayFunc(drawScene);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);
    glutMouseFunc(mouse);
    glutMotionFunc(motion);
    glutTimerFunc(16, update, 0);

    glutMainLoop();
    return 0;
}
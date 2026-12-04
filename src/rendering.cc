#define GL_SILENCE_DEPRECATION

#include "physics_engine.h"

#include <GLUT/glut.h>

#include <cstdio>
#include <cmath>
#include <string>

using namespace std;

namespace {

struct GradientBounds {
    double left;
    double right;
    double bottom;
    double top;

    GradientBounds(double leftValue, double rightValue, double bottomValue, double topValue): left(leftValue), right(rightValue), bottom(bottomValue), top(topValue) {}
};

struct GradientColors {
    float startRed;
    float startGreen;
    float startBlue;
    float endRed;
    float endGreen;
    float endBlue;
};

void drawText(double x, double y, const string& text, void* font = GLUT_BITMAP_HELVETICA_18) {
    glRasterPos2d(x, y);
    for(char c : text) {
        glutBitmapCharacter(font, c);
    }
}

void drawCircle(double cx, double cy, double radius, int segments, bool filled) {
    glBegin((filled)? GL_TRIANGLE_FAN : GL_LINE_LOOP);
    if(filled) {
        glVertex2d(cx, cy);
    }

    for(int i = 0; i <= segments; ++i) {
        double angle = (2.0 * M_PI * i) / segments;
        glVertex2d(cx + cos(angle) * radius, cy + sin(angle) * radius);
    }
    glEnd();
}

void drawArrow(Vec2 from, Vec2 to) {
    glLineWidth(3.0f);
    glBegin(GL_LINES);
    glVertex2d(from.x, from.y);
    glVertex2d(to.x, to.y);
    glEnd();

    Vec2 direction = {to.x - from.x, to.y - from.y};
    double length = hypot(direction.x, direction.y);
    if(length < 1.0) {
        return;
    }

    direction.x /= length;
    direction.y /= length;
    Vec2 normal = {-direction.y, direction.x};
    Vec2 left = {
        to.x - direction.x * 18.0 + normal.x * 9.0,
        to.y - direction.y * 18.0 + normal.y * 9.0
    };
    Vec2 right = {
        to.x - direction.x * 18.0 - normal.x * 9.0,
        to.y - direction.y * 18.0 - normal.y * 9.0
    };

    glBegin(GL_TRIANGLES);
    glVertex2d(to.x, to.y);
    glVertex2d(left.x, left.y);
    glVertex2d(right.x, right.y);
    glEnd();
}

void drawHorizontalGradient(const GradientBounds& bounds, const GradientColors& colors) {
    glBegin(GL_QUADS);
    glColor3f(colors.startRed, colors.startGreen, colors.startBlue);
    glVertex2d(bounds.left, bounds.bottom);
    glVertex2d(bounds.left, bounds.top);
    glColor3f(colors.endRed, colors.endGreen, colors.endBlue);
    glVertex2d(bounds.right, bounds.top);
    glVertex2d(bounds.right, bounds.bottom);
    glEnd();
}

void drawVerticalGradient(const GradientBounds& bounds, const GradientColors& colors) {
    glBegin(GL_QUADS);
    glColor3f(colors.startRed, colors.startGreen, colors.startBlue);
    glVertex2d(bounds.left, bounds.bottom);
    glVertex2d(bounds.right, bounds.bottom);
    glColor3f(colors.endRed, colors.endGreen, colors.endBlue);
    glVertex2d(bounds.right, bounds.top);
    glVertex2d(bounds.left, bounds.top);
    glEnd();
}

}

void drawScene() {
    glClearColor(0.012f, 0.015f, 0.020f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, windowWidth, 0, windowHeight);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    drawVerticalGradient({0.0, static_cast<double>(windowWidth), 72.0, static_cast<double>(windowHeight)}, {0.014f, 0.017f, 0.022f, 0.026f, 0.034f, 0.046f});
    drawHorizontalGradient({0.0, static_cast<double>(windowWidth), 0.0, 72.0}, {0.010f, 0.013f, 0.017f, 0.020f, 0.030f, 0.032f});

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glLineWidth(1.0f);
    glBegin(GL_LINES);
    for(int x = 0; x <= windowWidth; x += 50) {
        if(x % 250 == 0) {
            glColor4f(0.18f, 0.52f, 1.0f, 0.52f);
        }
        else {
            glColor4f(0.12f, 0.34f, 0.68f, 0.28f);
        }
        glVertex2d(x, 72);
        glVertex2d(x, windowHeight);
    }
    for(int y = 100; y <= windowHeight; y += 50) {
        if(y % 250 == 0) {
            glColor4f(0.18f, 0.52f, 1.0f, 0.52f);
        }
        else {
            glColor4f(0.12f, 0.34f, 0.68f, 0.28f);
        }
        glVertex2d(0, y);
        glVertex2d(windowWidth, y);
    }
    glEnd();

    if(trail.size() > 1) {
        glLineWidth(2.5f);
        glBegin(GL_LINE_STRIP);
        for(size_t i = 0; i < trail.size(); ++i) {
            double t = static_cast<double>(i) / trail.size();
            glColor4f(0.08f + 0.04f * t, 0.92f - 0.12f * t, 0.42f + 0.58f * t, 0.12f + 0.75f * t);
            glVertex2d(trail[i].x, trail[i].y);
        }
        glEnd();
    }
    glDisable(GL_BLEND);

    glColor3f(0.02f, 0.82f, 0.42f);
    drawCircle(ball.position.x, ball.position.y, ball.radius, 64, true);
    glColor3f(0.46f, 1.0f, 0.74f);
    drawCircle(ball.position.x - ball.radius * 0.28, ball.position.y + ball.radius * 0.32, ball.radius * 0.28, 32, true);

    Vec2 velocityEnd = {
        ball.position.x + ball.velocity.x * 0.18,
        ball.position.y + ball.velocity.y * 0.18
    };
    glColor3f(0.12f, 0.72f, 1.0f);
    drawArrow(ball.position, velocityEnd);

    if(dragging) {
        glColor3f(0.24f, 1.0f, 0.52f);
        drawArrow(dragStart, dragCurrent);
        drawText(dragCurrent.x + 12, dragCurrent.y + 12, "release to launch");
    }

    char stats[256];
    double speed = hypot(ball.velocity.x, ball.velocity.y);
    snprintf(stats, sizeof(stats), "speed: %.0f px/s   gravity: %.0f   bounce: %.2f   friction: %.3f", speed, gravity, restitution, friction);

    glColor3f(0.84f, 0.90f, 0.96f);
    drawText(22, 48, stats, GLUT_BITMAP_HELVETICA_12);

    glColor3f(0.62f, 0.72f, 0.82f);
    drawText(22, 22, "Drag the ball to launch  |  Space pause  |  R reset  |  g/f gravity  |  b/n bounce  |  +/- friction", GLUT_BITMAP_HELVETICA_12);

    glColor3f(0.24f, (paused)? 0.72f : 1.0f, (paused)? 1.0f : 0.52f);
    drawText(windowWidth - 145, 48, (paused)? "PAUSED" : "RUNNING", GLUT_BITMAP_HELVETICA_18);

    glutSwapBuffers();
}
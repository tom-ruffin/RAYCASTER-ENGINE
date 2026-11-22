//
// Created by Tom on 22/11/2026.
//
#include <stdio.h>
#include <stdlib.h>
#include <GL/gl.h>
#include <GL/glu.h>
#include <GL/glut.h>

float px, py; //player positons

void drawPlayer() {
    glColor3f(0,1,0);
    glPointSize(8);
    glBegin(GL_POINTS);
    glVertex2i(px,py);
    glEnd();
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    drawPlayer();
    glutSwapBuffers();
}

void buttons(unsigned char key, int x, int y) {
    if (key =='q') {px -= 5;}
    if (key =='d') {px += 5;}
    if (key =='z') {py -= 5;}
    if (key =='s') {py += 5;}
    glutPostRedisplay();
}

void init() {
    glClearColor(0.3,0.3,0.3,0);
    gluOrtho2D(0,1024,512,0);
    px = 300; py = 300; // initialize player position
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA);
    glutInitWindowSize(1024, 512);
    glutCreateWindow("Raycaster - Engine");
    init();
    glutDisplayFunc(display);
    glutKeyboardFunc(buttons); //reference button function in the OpenGL keyboard func
    glutMainLoop();
}
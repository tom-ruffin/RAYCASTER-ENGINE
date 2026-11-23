//
// Created by Tom on 22/11/2026.
//
#include <stdio.h>
#include <stdlib.h>
#include <GL/gl.h>
#include <GL/glu.h>
#include <GL/glut.h>
#include <math.h>
#define pi 3.1415926535

float px, py, pdeltax, pdeltay, pangle; //player positons

void drawPlayer() {
    glColor3f(0,1,0);
    glPointSize(8);
    glBegin(GL_POINTS);
    glVertex2i(px,py);
    glEnd();

    //adds a line to the player to see the direction he is looking in
    glLineWidth(3);
    glBegin(GL_LINES);
    glVertex2i(px,py);
    glVertex2i(px+pdeltax*5,py+pdeltay*5);
    glEnd();
}

int mapX=8, mapY=8, mapS=64;
int map[]={
    1,1,1,1,1,1,1,1,
    1,0,1,0,0,0,0,1,
    1,0,1,0,0,0,0,1,
    1,0,0,0,0,0,0,1,
    1,0,0,0,0,1,0,1,
    1,0,0,0,0,0,0,1,
    1,1,1,1,1,1,1,1,
};

void drawMap2D() {
    int x,y,xo,yo;
    for (y=0; y<mapY; y++) {
        for (x=0; x<mapX; x++) {
            //calculates the index of the square with y*mapX+x
            //for example : mapX = 8, the square of coords(y = 3, x = 4)
            //has for index 2*8 + 3 = 19
            if (map[y*mapX+x]==1) { glColor3f(1,1,1); } else { glColor3f(0,0,0); }
            xo = x*mapS; yo = y*mapS;
            glBegin(GL_QUADS); //indicates that we are going to give the 4 vertices of a shape with glVertex2i
            //glVertex2i -> 2 for 2D and i for integer
            glVertex2i(xo+1,yo+1); //top left
            glVertex2i(xo+1,yo+mapS-1); //bottom left
            glVertex2i(xo+mapS-1,yo+mapS-1); //bottom right
            glVertex2i(xo+mapS-1,yo+1); //top right
            glEnd();
        }
    }
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    drawMap2D();
    drawPlayer();
    glutSwapBuffers();
}

void buttons(unsigned char key, int x, int y) {
    if (key =='q') {pangle -= 0.1; if (pangle<0){ pangle+=2*pi; } pdeltax = cos(pangle)*5; pdeltay = sin(pangle)*5;}
    if (key =='d') {pangle += 0.1; if (pangle>2*pi){ pangle-=2*pi; } pdeltax = cos(pangle)*5; pdeltay = sin(pangle)*5;}
    if (key =='z') {px += pdeltax;  py += pdeltay;}
    if (key =='s') {px -= pdeltax;  py -= pdeltay;}
    glutPostRedisplay();
}

void init() {
    glClearColor(0.3,0.3,0.3,0);
    gluOrtho2D(0,1024,512,0);
    px = 300; py = 300;  pdeltax = cos(pangle)*5; pdeltay = sin(pangle)*5;// initialize player position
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
#ifndef OBJECTS_H
#define OBJECTS_H
#include "CSCIx229.h"

// Shared rendering state defined in hw3.c
extern unsigned int texture[];
extern int ntex;

// Texture indices
#define TEX_TRUNK  0
#define TEX_PLANE  1
#define TEX_WATER  2
#define TEX_BRICK  3
#define TEX_WOOD  4
#define TEX_GRASS  5
#define TEX_LEAF  6
#define TEX_ROAD  7
#define TEX_WINDOW 8

// Object draw functions
void land(double dx, double dy, double dz);
void house(double x, double y, double z, double dx, double dy, double dz, double th);
void tree(double x, double y, double z, double s);
void SolidPlane(double x, double y, double z,
                double dx, double dy, double dz,
                double ux, double uy, double uz,
                double s);
void car(double x, double y, double z, double s, double th);
void streetlamp(double x, double y, double z, double s);
void stopsign(double x, double y, double z, double s);
void bridge(double x, double y, double z, double s);
void fence(double cx, double cy, double cz, double hx, double hy);
void boat(double x, double y, double z, double s);
void giraffe(double x, double y, double z, double s);
void bus(double x, double y, double z, double s);
void busstop(double x, double y, double z, double s);
void fractaltree(double x, double y, double z, double s);
void trafficlight(double x, double y, double z, double s);

#endif



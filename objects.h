#ifndef OBJECTS_H
#define OBJECTS_H
#include "CSCIx229.h"

// Shared rendering state defined in final.c
extern unsigned int texture[];
extern unsigned int sky[];
extern int ntex;
extern int daylight;

// Shared bounding disc/polygon defined in final.c
typedef struct{
    int type; // 0 for disc, 1 for polygon
    float wx, wy, th;
    float r;
    int n;
    float vx[8];
    float vy[8];
} Bound;
extern Bound bound_table[32];
extern int n_bound;
extern double carX, carY, carTh;
int carCollide(double cx, double cy);
void drawBounds(void);


// Texture indices
#define TEX_TRUNK    0
#define TEX_PLANE    1
#define TEX_WATER    2
#define TEX_BRICK    3
#define TEX_WOOD     4
#define TEX_GRASS    5
#define TEX_LEAF     6
#define TEX_ROAD     7
#define TEX_WINDOW   8

// Object draw functions
void Sky(double D);
void land(double dx, double dy, double dz);
void pond(double x, double y, double z, double rx, double ry);
void house(double x, double y, double z, double dx, double dy, double dz, double th);
void tree(double x, double y, double z, double s);
void SolidPlane(double x, double y, double z,
                double dx, double dy, double dz,
                double ux, double uy, double uz,
                double s);
void car(double x, double y, double z, double s, double th);
void streetlamp(double x, double y, double z, double th, double s);
void stopsign(double x, double y, double z, double th, double s);
void bridge(double x, double y, double z, double s);
void fence(double cx, double cy, double cz, double hx, double hy, double th);
void boat(double x, double y, double z, double s);
void giraffe(double x, double y, double z, double s);
void bus(double x, double y, double z, double s);
void busstop(double x, double y, double z, double s, double th);
void fractaltree(double x, double y, double z, double s);
void trafficlight(double x, double y, double z, double s);
void lsystem(double x, double y, double z, double s, double th,
             const char* axiom, const char* rule, int depth,
             double segLen, double angle, double radius);

#endif
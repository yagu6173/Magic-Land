#include "../objects.h"

/* ================================================================
 *  traffic.c — stopsign, streetlamp, trafficlight, giraffe
 * ================================================================ */

/* Shared pole helper — used by all three objects in this file */
static void Pole(double r, double z0, double z1)
{
   glBegin(GL_QUAD_STRIP);
   for (int a = 0; a <= 360; a += 20)
   {
      glNormal3d(Cos(a), Sin(a), 0);
      glVertex3d(r*Cos(a), r*Sin(a), z0);
      glVertex3d(r*Cos(a), r*Sin(a), z1);
   }
   glEnd();
}

/* ── stopsign ──────────────────────────────────────────────────── */

void stopsign(double x, double y, double z, double th, double s)
{
   bound_table[n_bound++] = (Bound){.type=0, .wx=(float)x, .wy=(float)y, .r=(float)(0.025*s)};
   glPushMatrix();
   glTranslated(x, y, z);
   glRotated(th, 0, 0, 1);
   glScaled(s, s, s);

   glDisable(GL_TEXTURE_2D);

   glColor3f(0.28, 0.28, 0.30);
   Pole(0.025, 0, 1.3);

   glColor3f(1.0, 1.0, 1.0);
   glNormal3f(-1, 0, 0);
   glBegin(GL_POLYGON);
   for (int i = 0; i < 8; i++)
   {
      double ang = 22.5 + i*45.0;
      glVertex3f(0.01, 0.22*Cos(ang), 1.3 + 0.22*Sin(ang));
   }
   glEnd();

   glColor3f(0.85, 0.05, 0.05);
   glNormal3f(-1, 0, 0);
   glBegin(GL_POLYGON);
   for (int i = 0; i < 8; i++)
   {
      double ang = 22.5 + i*45.0;
      glVertex3f(0, 0.20*Cos(ang), 1.3 + 0.20*Sin(ang));
   }
   glEnd();

   glColor3f(0.55, 0.55, 0.55);
   glBegin(GL_QUADS);
   for (int i = 0; i < 8; i++)
   {
      double a1  = 22.5 + i*45.0;
      double a2  = 22.5 + (i+1)*45.0;
      double mid = 22.5 + (i+0.5)*45.0;
      float y1 = 0.20*Cos(a1),  z1 = 1.3 + 0.20*Sin(a1);
      float y2 = 0.20*Cos(a2),  z2 = 1.3 + 0.20*Sin(a2);
      glNormal3f(0, Cos(mid), Sin(mid));
      glVertex3f(0.00, y1, z1);
      glVertex3f(0.00, y2, z2);
      glVertex3f(0.05, y2, z2);
      glVertex3f(0.05, y1, z1);
   }
   glEnd();

   glColor3f(0.60, 0.03, 0.03);
   glNormal3f(+1, 0, 0);
   glBegin(GL_POLYGON);
   for (int i = 7; i >= 0; i--)
   {
      double ang = 22.5 + i*45.0;
      glVertex3f(0.05, 0.20*Cos(ang), 1.3 + 0.20*Sin(ang));
   }
   glEnd();

   glPopMatrix();
}

/* ── streetlamp ────────────────────────────────────────────────── */

void streetlamp(double x, double y, double z, double th, double s)
{
   bound_table[n_bound++] = (Bound){.type=0, .wx=(float)x, .wy=(float)y, .r=(float)(0.03*s)};
   glPushMatrix();
   glTranslated(x, y, z);
   glRotated(th, 0, 0, 1);
   glScaled(s, s, s);

   glDisable(GL_TEXTURE_2D);

   glColor3f(0.28, 0.28, 0.30);
   Pole(0.03, 0, 1.2);

   glBegin(GL_QUADS);
   glNormal3f(0, 0, +1);
   glVertex3f(   0, -0.02, 1.22); glVertex3f(-0.25, -0.02, 1.22);
   glVertex3f(-0.25, +0.02, 1.22); glVertex3f(   0, +0.02, 1.22);
   glNormal3f(0, 0, -1);
   glVertex3f(   0, +0.02, 1.18); glVertex3f(-0.25, +0.02, 1.18);
   glVertex3f(-0.25, -0.02, 1.18); glVertex3f(   0, -0.02, 1.18);
   glNormal3f(0, +1, 0);
   glVertex3f(   0, +0.02, 1.18); glVertex3f(-0.25, +0.02, 1.18);
   glVertex3f(-0.25, +0.02, 1.22); glVertex3f(   0, +0.02, 1.22);
   glNormal3f(0, -1, 0);
   glVertex3f(-0.25, -0.02, 1.18); glVertex3f(   0, -0.02, 1.18);
   glVertex3f(   0, -0.02, 1.22); glVertex3f(-0.25, -0.02, 1.22);
   glNormal3f(-1, 0, 0);
   glVertex3f(-0.25, -0.02, 1.18); glVertex3f(-0.25, +0.02, 1.18);
   glVertex3f(-0.25, +0.02, 1.22); glVertex3f(-0.25, -0.02, 1.22);
   glEnd();

   glColor3f(0.15, 0.15, 0.18);
   glBegin(GL_QUADS);
   glNormal3f(0, 0, +1);
   glVertex3f(-0.18, -0.06, 1.18); glVertex3f(-0.32, -0.06, 1.18);
   glVertex3f(-0.32, +0.06, 1.18); glVertex3f(-0.18, +0.06, 1.18);
   glNormal3f(0, +1, 0);
   glVertex3f(-0.18, +0.06, 1.05); glVertex3f(-0.32, +0.06, 1.05);
   glVertex3f(-0.32, +0.06, 1.18); glVertex3f(-0.18, +0.06, 1.18);
   glNormal3f(0, -1, 0);
   glVertex3f(-0.32, -0.06, 1.05); glVertex3f(-0.18, -0.06, 1.05);
   glVertex3f(-0.18, -0.06, 1.18); glVertex3f(-0.32, -0.06, 1.18);
   glNormal3f(-1, 0, 0);
   glVertex3f(-0.32, -0.06, 1.05); glVertex3f(-0.32, +0.06, 1.05);
   glVertex3f(-0.32, +0.06, 1.18); glVertex3f(-0.32, -0.06, 1.18);
   glNormal3f(+1, 0, 0);
   glVertex3f(-0.18, +0.06, 1.05); glVertex3f(-0.18, -0.06, 1.05);
   glVertex3f(-0.18, -0.06, 1.18); glVertex3f(-0.18, +0.06, 1.18);
   glEnd();

   glDisable(GL_LIGHTING);
   glColor3f(1.0, 1.0, 0.55);
   glBegin(GL_TRIANGLE_FAN);
   glVertex3f(-0.25, 0, 1.05);
   for (int a = 0; a <= 360; a += 20)
      glVertex3f(-0.25 + 0.07*Cos(a), 0.07*Sin(a), 1.05);
   glEnd();
   glEnable(GL_LIGHTING);

   glPopMatrix();
}

/* ── trafficlight ──────────────────────────────────────────────── */

void trafficlight(double x, double y, double z, double s)
{
   bound_table[n_bound++] = (Bound){.type=0, .wx=(float)x, .wy=(float)y, .r=(float)(0.03*s)};

   glPushMatrix();
   glTranslated(x, y, z);
   glScaled(s, s, s);

   glDisable(GL_TEXTURE_2D);

   glColor3f(0.28, 0.28, 0.30);
   Pole(0.03, 0, 1.08);

   const double HX  =  0.09;
   const double HY  =  0.07;
   const double HZb =  1.08;
   const double HZt =  1.54;

   glColor3f(0.12, 0.12, 0.14);
   glBegin(GL_QUADS);
   glNormal3d(0, -1, 0);
   glVertex3d(-HX, -HY, HZb); glVertex3d(+HX, -HY, HZb);
   glVertex3d(+HX, -HY, HZt); glVertex3d(-HX, -HY, HZt);
   glNormal3d(0, +1, 0);
   glVertex3d(+HX, +HY, HZb); glVertex3d(-HX, +HY, HZb);
   glVertex3d(-HX, +HY, HZt); glVertex3d(+HX, +HY, HZt);
   glNormal3d(-1, 0, 0);
   glVertex3d(-HX, +HY, HZb); glVertex3d(-HX, -HY, HZb);
   glVertex3d(-HX, -HY, HZt); glVertex3d(-HX, +HY, HZt);
   glNormal3d(+1, 0, 0);
   glVertex3d(+HX, -HY, HZb); glVertex3d(+HX, +HY, HZb);
   glVertex3d(+HX, +HY, HZt); glVertex3d(+HX, -HY, HZt);
   glNormal3d(0, 0, +1);
   glVertex3d(-HX, -HY, HZt); glVertex3d(+HX, -HY, HZt);
   glVertex3d(+HX, +HY, HZt); glVertex3d(-HX, +HY, HZt);
   glNormal3d(0, 0, -1);
   glVertex3d(-HX, +HY, HZb); glVertex3d(+HX, +HY, HZb);
   glVertex3d(+HX, -HY, HZb); glVertex3d(-HX, -HY, HZb);
   glEnd();

   glColor3f(0.10, 0.10, 0.12);
   const double LR  = 0.055;
   const double ZR  = HZb + 0.38;
   const double ZY  = HZb + 0.23;
   const double ZG  = HZb + 0.08;
   const double VS  = 0.02;
   const double VD  = 0.05;

   double visorZ[3] = { ZR, ZY, ZG };
   for (int v = 0; v < 3; v++)
   {
      double vz = visorZ[v] + LR + VS;
      glBegin(GL_QUADS);
      glNormal3d(0, 0, +1);
      glVertex3d(-LR, -HY,    vz+VS); glVertex3d(+LR, -HY,    vz+VS);
      glVertex3d(+LR, -HY-VD, vz+VS); glVertex3d(-LR, -HY-VD, vz+VS);
      glNormal3d(0, -1, 0);
      glVertex3d(-LR, -HY-VD, vz-VS); glVertex3d(+LR, -HY-VD, vz-VS);
      glVertex3d(+LR, -HY-VD, vz+VS); glVertex3d(-LR, -HY-VD, vz+VS);
      glNormal3d(0, 0, -1);
      glVertex3d(+LR, -HY,    vz-VS); glVertex3d(-LR, -HY,    vz-VS);
      glVertex3d(-LR, -HY-VD, vz-VS); glVertex3d(+LR, -HY-VD, vz-VS);
      glEnd();
   }

   const double LY = -HY - 0.002;

   glEnable(GL_POLYGON_OFFSET_FILL);
   glPolygonOffset(-1, -1);

   glDisable(GL_LIGHTING);
   glColor3f(1.0f, 0.08f, 0.08f);
   glBegin(GL_TRIANGLE_FAN);
   glVertex3d(0, LY, ZR);
   for (int a = 0; a <= 360; a += 15)
      glVertex3d(LR*Cos(a), LY, ZR + LR*Sin(a));
   glEnd();
   glEnable(GL_LIGHTING);

   glColor3f(0.25f, 0.16f, 0.00f);
   glNormal3d(0, -1, 0);
   glBegin(GL_TRIANGLE_FAN);
   glVertex3d(0, LY, ZY);
   for (int a = 0; a <= 360; a += 15)
      glVertex3d(LR*Cos(a), LY, ZY + LR*Sin(a));
   glEnd();

   glColor3f(0.00f, 0.18f, 0.04f);
   glBegin(GL_TRIANGLE_FAN);
   glVertex3d(0, LY, ZG);
   for (int a = 0; a <= 360; a += 15)
      glVertex3d(LR*Cos(a), LY, ZG + LR*Sin(a));
   glEnd();

   glDisable(GL_POLYGON_OFFSET_FILL);

   glPopMatrix();
}


/* ── giraffe ───────────────────────────────────────────────────── */

static void Box_G(double x0, double x1, double y0, double y1, double z0, double z1)
{
   glBegin(GL_QUADS);
   glNormal3d( 0,  0, -1); glVertex3d(x0,y0,z0); glVertex3d(x1,y0,z0); glVertex3d(x1,y1,z0); glVertex3d(x0,y1,z0);
   glNormal3d( 0,  0, +1); glVertex3d(x0,y0,z1); glVertex3d(x0,y1,z1); glVertex3d(x1,y1,z1); glVertex3d(x1,y0,z1);
   glNormal3d( 0, -1,  0); glVertex3d(x0,y0,z0); glVertex3d(x0,y0,z1); glVertex3d(x1,y0,z1); glVertex3d(x1,y0,z0);
   glNormal3d( 0, +1,  0); glVertex3d(x0,y1,z0); glVertex3d(x1,y1,z0); glVertex3d(x1,y1,z1); glVertex3d(x0,y1,z1);
   glNormal3d(-1,  0,  0); glVertex3d(x0,y0,z0); glVertex3d(x0,y1,z0); glVertex3d(x0,y1,z1); glVertex3d(x0,y0,z1);
   glNormal3d(+1,  0,  0); glVertex3d(x1,y0,z0); glVertex3d(x1,y0,z1); glVertex3d(x1,y1,z1); glVertex3d(x1,y1,z0);
   glEnd();
}

static void Cyl(double r, double z0, double z1)
{
   glBegin(GL_QUAD_STRIP);
   for (int a = 0; a <= 360; a += 20)
   {
      glNormal3d(Cos(a), Sin(a), 0);
      glVertex3d(r*Cos(a), r*Sin(a), z0);
      glVertex3d(r*Cos(a), r*Sin(a), z1);
   }
   glEnd();
}

void giraffe(double x, double y, double z, double s)
{
   const double LEG_H  = 0.55;
   const double BODY_T = 0.20;
   const double BZ     = LEG_H;

   bound_table[n_bound++] = (Bound){.type=0, .wx=(float)(x-0.11*s), .wy=(float)(y-0.30*s), .r=(float)(0.04*s)};
   bound_table[n_bound++] = (Bound){.type=0, .wx=(float)(x+0.11*s), .wy=(float)(y-0.30*s), .r=(float)(0.04*s)};
   bound_table[n_bound++] = (Bound){.type=0, .wx=(float)(x+0.11*s), .wy=(float)(y+0.30*s), .r=(float)(0.04*s)};
   bound_table[n_bound++] = (Bound){.type=0, .wx=(float)(x-0.11*s), .wy=(float)(y+0.30*s), .r=(float)(0.04*s)};

   glPushMatrix();
   glTranslated(x, y, z);
   glScaled(s, s, s);

   glDisable(GL_TEXTURE_2D);

   // ---- Legs ----
   glColor3f(0.75, 0.52, 0.18);
   glPushMatrix(); glTranslated(+0.11, +0.30, 0); Cyl(0.04, 0, LEG_H); glPopMatrix();
   glPushMatrix(); glTranslated(-0.11, +0.30, 0); Cyl(0.04, 0, LEG_H); glPopMatrix();
   glPushMatrix(); glTranslated(+0.11, -0.30, 0); Cyl(0.04, 0, LEG_H); glPopMatrix();
   glPushMatrix(); glTranslated(-0.11, -0.30, 0); Cyl(0.04, 0, LEG_H); glPopMatrix();

   // ---- Body ----
   glColor3f(0.86, 0.60, 0.20);
   Box_G(-0.17, +0.17, -0.38, +0.38, BZ, BZ + BODY_T);

   // ---- Neck + head ----
   glPushMatrix();
   glTranslated(0, 0.36, BZ + BODY_T);
   glRotated(-30, 1, 0, 0);

   glColor3f(0.86, 0.60, 0.20);
   Box_G(-0.07, +0.07, -0.07, +0.07, 0, 0.78);

   glTranslated(0, 0, 0.78);

   glColor3f(0.80, 0.54, 0.17);
   Box_G(-0.09, +0.09, -0.20, +0.06, 0, 0.13);

   glColor3f(0.18, 0.10, 0.04);
   glNormal3d(0, -1, 0);
   glBegin(GL_QUADS);
   glVertex3d(+0.04, -0.20, 0.03); glVertex3d(+0.07, -0.20, 0.03);
   glVertex3d(+0.07, -0.20, 0.06); glVertex3d(+0.04, -0.20, 0.06);
   glVertex3d(-0.07, -0.20, 0.03); glVertex3d(-0.04, -0.20, 0.03);
   glVertex3d(-0.04, -0.20, 0.06); glVertex3d(-0.07, -0.20, 0.06);
   glEnd();

   glColor3f(0.08, 0.05, 0.02);
   glPushMatrix(); glTranslated(+0.09, -0.04, 0.08); Cyl(0.024, 0, 0.006); glPopMatrix();
   glPushMatrix(); glTranslated(-0.09, -0.04, 0.08); Cyl(0.024, 0, 0.006); glPopMatrix();

   glColor3f(0.48, 0.30, 0.10);
   glPushMatrix(); glTranslated(+0.04, -0.02, 0.13); Cyl(0.020, 0, 0.10); glPopMatrix();
   glPushMatrix(); glTranslated(-0.04, -0.02, 0.13); Cyl(0.020, 0, 0.10); glPopMatrix();

   glPopMatrix();

   // ---- Spots ----
   glEnable(GL_POLYGON_OFFSET_FILL);
   glPolygonOffset(-1, -1);
   glColor3f(0.48, 0.26, 0.06);

   glBegin(GL_QUADS);
   glNormal3d(+1, 0, 0);
   glVertex3d(+0.17, +0.06, BZ+0.04); glVertex3d(+0.17, +0.23, BZ+0.04);
   glVertex3d(+0.17, +0.23, BZ+0.14); glVertex3d(+0.17, +0.06, BZ+0.14);
   glVertex3d(+0.17, -0.24, BZ+0.08); glVertex3d(+0.17, -0.08, BZ+0.08);
   glVertex3d(+0.17, -0.08, BZ+0.18); glVertex3d(+0.17, -0.24, BZ+0.18);
   glNormal3d(-1, 0, 0);
   glVertex3d(-0.17, -0.22, BZ+0.06); glVertex3d(-0.17, -0.06, BZ+0.06);
   glVertex3d(-0.17, -0.06, BZ+0.16); glVertex3d(-0.17, -0.22, BZ+0.16);
   glVertex3d(-0.17, +0.10, BZ+0.09); glVertex3d(-0.17, +0.27, BZ+0.09);
   glVertex3d(-0.17, +0.27, BZ+0.19); glVertex3d(-0.17, +0.10, BZ+0.19);
   glNormal3d(0, 0, +1);
   glVertex3d(-0.09, -0.12, BZ+BODY_T); glVertex3d(+0.09, -0.12, BZ+BODY_T);
   glVertex3d(+0.09, +0.10, BZ+BODY_T); glVertex3d(-0.09, +0.10, BZ+BODY_T);
   glEnd();

   glDisable(GL_POLYGON_OFFSET_FILL);

   glPopMatrix();
}
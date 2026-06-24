#include "../objects.h"

/* ================================================================
 *  vehicles.c — car, plane, bus, boat
 * ================================================================ */

 /* ── car ───────────────────────────────────────────────────────── */

static void DrawWheel(double r, double ri, double hw)
{
   glBegin(GL_QUAD_STRIP);
   for (int a = 0; a <= 360; a += 20)
   {
      glNormal3d(0, Cos(a), Sin(a));
      glVertex3d(-hw, r*Cos(a), r*Sin(a));
      glVertex3d(+hw, r*Cos(a), r*Sin(a));
   }
   glEnd();

   glNormal3d(+1, 0, 0);
   glBegin(GL_QUAD_STRIP);
   for (int a = 0; a <= 360; a += 20)
   {
      glVertex3d(+hw,  r*Cos(a),  r*Sin(a));
      glVertex3d(+hw, ri*Cos(a), ri*Sin(a));
   }
   glEnd();

   glNormal3d(-1, 0, 0);
   glBegin(GL_QUAD_STRIP);
   for (int a = 0; a <= 360; a += 20)
   {
      glVertex3d(-hw, ri*Cos(a), ri*Sin(a));
      glVertex3d(-hw,  r*Cos(a),  r*Sin(a));
   }
   glEnd();
}

void car(double x, double y, double z, double s, double th)
{

   glPushMatrix();
   glTranslated(x, y, z);
   glRotated(th, 0, 0, 1);
   glScaled(s, s, s);

   glDisable(GL_TEXTURE_2D);

   // ---- Chassis ----
   glColor3f(0.85, 0.05, 0.05);
   glBegin(GL_QUADS);
   glNormal3f(0, 0, -1);
   glVertex3f(-0.3,-0.9,0.18); glVertex3f(-0.3,+0.9,0.18);
   glVertex3f(+0.3,+0.9,0.18); glVertex3f(+0.3,-0.9,0.18);
   glNormal3f(0, 0, +1);
   glVertex3f(-0.3,-0.9,0.45); glVertex3f(+0.3,-0.9,0.45);
   glVertex3f(+0.3,+0.9,0.45); glVertex3f(-0.3,+0.9,0.45);
   glNormal3f(0, +1, 0);
   glVertex3f(-0.3,+0.9,0.18); glVertex3f(-0.3,+0.9,0.45);
   glVertex3f(+0.3,+0.9,0.45); glVertex3f(+0.3,+0.9,0.18);
   glNormal3f(0, -1, 0);
   glVertex3f(+0.3,-0.9,0.18); glVertex3f(+0.3,-0.9,0.45);
   glVertex3f(-0.3,-0.9,0.45); glVertex3f(-0.3,-0.9,0.18);
   glNormal3f(+1, 0, 0);
   glVertex3f(+0.3,-0.9,0.18); glVertex3f(+0.3,+0.9,0.18);
   glVertex3f(+0.3,+0.9,0.45); glVertex3f(+0.3,-0.9,0.45);
   glNormal3f(-1, 0, 0);
   glVertex3f(-0.3,+0.9,0.18); glVertex3f(-0.3,-0.9,0.18);
   glVertex3f(-0.3,-0.9,0.45); glVertex3f(-0.3,+0.9,0.45);
   glEnd();

   // ---- Cabin ----
   glColor3f(0.65, 0.03, 0.03);
   glBegin(GL_QUADS);
   glNormal3f(0, 0, -1);
   glVertex3f(-0.25,-0.5,0.45); glVertex3f(+0.25,-0.5,0.45);
   glVertex3f(+0.25,+0.5,0.45); glVertex3f(-0.25,+0.5,0.45);
   glNormal3f(0, 0, +1);
   glVertex3f(-0.25,-0.5,0.72); glVertex3f(-0.25,+0.5,0.72);
   glVertex3f(+0.25,+0.5,0.72); glVertex3f(+0.25,-0.5,0.72);
   glNormal3f(0, +1, 0);
   glVertex3f(-0.25,+0.5,0.45); glVertex3f(-0.25,+0.5,0.72);
   glVertex3f(+0.25,+0.5,0.72); glVertex3f(+0.25,+0.5,0.45);
   glNormal3f(0, -1, 0);
   glVertex3f(+0.25,-0.5,0.45); glVertex3f(+0.25,-0.5,0.72);
   glVertex3f(-0.25,-0.5,0.72); glVertex3f(-0.25,-0.5,0.45);
   glNormal3f(+1, 0, 0);
   glVertex3f(+0.25,-0.5,0.45); glVertex3f(+0.25,+0.5,0.45);
   glVertex3f(+0.25,+0.5,0.72); glVertex3f(+0.25,-0.5,0.72);
   glNormal3f(-1, 0, 0);
   glVertex3f(-0.25,+0.5,0.45); glVertex3f(-0.25,-0.5,0.45);
   glVertex3f(-0.25,-0.5,0.72); glVertex3f(-0.25,+0.5,0.72);
   glEnd();

   // ---- Windows and headlights ----
   glEnable(GL_POLYGON_OFFSET_FILL);
   glPolygonOffset(-1, -1);

   glColor3f(0.5, 0.8, 1.0);
   glBegin(GL_QUADS);
   glNormal3f(+1, 0, 0);
   glVertex3f(+0.25,+0.4,0.50); glVertex3f(+0.25,+0.4,0.68);
   glVertex3f(+0.25,+0.05,0.68); glVertex3f(+0.25,+0.05,0.50);
   glVertex3f(+0.25,-0.05,0.50); glVertex3f(+0.25,-0.05,0.68);
   glVertex3f(+0.25,-0.4,0.68);  glVertex3f(+0.25,-0.4,0.50);
   glNormal3f(-1, 0, 0);
   glVertex3f(-0.25,+0.05,0.50); glVertex3f(-0.25,+0.05,0.68);
   glVertex3f(-0.25,+0.4,0.68);  glVertex3f(-0.25,+0.4,0.50);
   glVertex3f(-0.25,-0.4,0.50); glVertex3f(-0.25,-0.4,0.68);
   glVertex3f(-0.25,-0.05,0.68); glVertex3f(-0.25,-0.05,0.50);
   glNormal3f(0, +1, 0);
   glVertex3f(-0.20,+0.5,0.50); glVertex3f(-0.20,+0.5,0.68);
   glVertex3f(+0.20,+0.5,0.68); glVertex3f(+0.20,+0.5,0.50);
   glNormal3f(0, -1, 0);
   glVertex3f(+0.20,-0.5,0.50); glVertex3f(+0.20,-0.5,0.68);
   glVertex3f(-0.20,-0.5,0.68); glVertex3f(-0.20,-0.5,0.50);
   glEnd();

   glDisable(GL_LIGHTING);
   glColor3f(1.0, 1.0, 0.4);
   glBegin(GL_TRIANGLE_FAN);
   glVertex3f(+0.17, +0.9, 0.32);
   for (int a = 0; a <= 360; a += 20)
      glVertex3f(+0.17 + 0.06*Cos(a), +0.9, 0.32 + 0.06*Sin(a));
   glEnd();
   glBegin(GL_TRIANGLE_FAN);
   glVertex3f(-0.17, +0.9, 0.32);
   for (int a = 0; a <= 360; a += 20)
      glVertex3f(-0.17 + 0.06*Cos(a), +0.9, 0.32 + 0.06*Sin(a));
   glEnd();
   glEnable(GL_LIGHTING);

   glDisable(GL_POLYGON_OFFSET_FILL);

   // ---- Wheels ----
   glColor3f(0.12, 0.12, 0.12);
   glPushMatrix(); glTranslated(+0.25, +0.6, 0.18); DrawWheel(0.18, 0.07, 0.09); glPopMatrix();
   glPushMatrix(); glTranslated(-0.25, +0.6, 0.18); DrawWheel(0.18, 0.07, 0.09); glPopMatrix();
   glPushMatrix(); glTranslated(+0.25, -0.6, 0.18); DrawWheel(0.18, 0.07, 0.09); glPopMatrix();
   glPushMatrix(); glTranslated(-0.25, -0.6, 0.18); DrawWheel(0.18, 0.07, 0.09); glPopMatrix();

   glPopMatrix();
}


/* ── plane ─────────────────────────────────────────────────────── */

static void Canopy(double th, double ph)
{
   glNormal3d(Sin(th)*Cos(ph), Sin(ph), Cos(th)*Cos(ph));
   glVertex3d(Sin(th)*Cos(ph), Sin(ph), Cos(th)*Cos(ph));
}

void SolidPlane(double x,  double y,  double z,
                double dx, double dy, double dz,
                double ux, double uy, double uz,
                double s)
{
   // bound_table[n_bound++] = (Bound){.type=0, .wx=(float)x, .wy=(float)y, .r=(float)(0.6*s)};
   bound_table[n_bound++] = (Bound){.type=1, .wx=(float)x, .wy=(float)y, .th = 0.0,
                                    .n=3,
                                  .vx={ 0.0f*s, -0.5f*s,  0.5f*s},
                                  .vy={ 0.05f*s, -0.5f*s, -0.5f*s}};
   bound_table[n_bound++] = (Bound){.type=1, .wx=(float)x, .wy=(float)y, .th = 0.0,
                                    .n=4,
                                  .vx={ -0.05f*s,  +0.05f*s,  0.05f*s, -0.05f*s},
                                  .vy={ 0.0f*s, 0.0f*s, 0.5f*s, 0.5f*s}};
   
   const double wid  =  0.05;
   const double nose = +0.50;
   const double cone =  0.20;
   const double wing =  0.00;
   const double strk = -0.20;
   const double tail = -0.50;

   double D0 = sqrt(dx*dx+dy*dy+dz*dz);
   double X0 = dx/D0, Y0 = dy/D0, Z0 = dz/D0;
   double D1 = sqrt(ux*ux+uy*uy+uz*uz);
   double X1 = ux/D1, Y1 = uy/D1, Z1 = uz/D1;
   double X2 = Y0*Z1-Y1*Z0;
   double Y2 = Z0*X1-Z1*X0;
   double Z2 = X0*Y1-X1*Y0;
   double mat[16];
   mat[0]=X0; mat[4]=X1; mat[ 8]=X2; mat[12]=0;
   mat[1]=Y0; mat[5]=Y1; mat[ 9]=Y2; mat[13]=0;
   mat[2]=Z0; mat[6]=Z1; mat[10]=Z2; mat[14]=0;
   mat[3]= 0; mat[7]= 0; mat[11]= 0; mat[15]=1;

   glPushMatrix();
   glTranslated(x,y,z);
   glMultMatrixd(mat);
   glScaled(s,s,s);

   glColor3f(1,1,1);
   if (ntex)
   {
      glEnable(GL_TEXTURE_2D);
      glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
      glBindTexture(GL_TEXTURE_2D, texture[TEX_PLANE]);
   }
   glBegin(GL_TRIANGLES);
   for (int th=0; th<360; th+=30)
   {
      glNormal3f(1, Cos(th+15), Sin(th+15));
      glTexCoord2f((th+15)/360.0, 0); glVertex3f(nose, 0, 0);
      glNormal3f(1, Cos(th), Sin(th));
      glTexCoord2f(th/360.0, 1);      glVertex3f(cone, wid*Cos(th),    wid*Sin(th));
      glNormal3f(1, Cos(th+30), Sin(th+30));
      glTexCoord2f((th+30)/360.0, 1); glVertex3f(cone, wid*Cos(th+30), wid*Sin(th+30));
   }
   glEnd();
   if (ntex) glDisable(GL_TEXTURE_2D);

   glColor3f(1,1,1);
   if (ntex)
   {
      glEnable(GL_TEXTURE_2D);
      glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
      glBindTexture(GL_TEXTURE_2D, texture[TEX_PLANE]);
   }
   glBegin(GL_QUAD_STRIP);
   for (int th=0; th<=360; th+=30)
   {
      glNormal3d(0, Cos(th), Sin(th));
      glTexCoord2d(th/360.0, 1); glVertex3d(cone, wid*Cos(th), wid*Sin(th));
      glTexCoord2d(th/360.0, 0); glVertex3d(tail, wid*Cos(th), wid*Sin(th));
   }
   glEnd();
   if (ntex) glDisable(GL_TEXTURE_2D);

   glDisable(GL_LIGHTING);
   glColor3f(1,0.8,0);
   glBegin(GL_TRIANGLE_FAN);
   glVertex3d(tail, 0.0, 0.0);
   for (int th=0; th<=360; th+=30)
      glVertex3d(tail, wid*Cos(th), wid*Sin(th));
   glEnd();
   glEnable(GL_LIGHTING);

   glPushMatrix();
   glTranslated(0.15, wid, 0);
   glScaled(0.05, 0.03, 0.03);
   glColor3f(1,1,1);
   for (int ph=-30; ph<90; ph+=30)
   {
      glBegin(GL_QUAD_STRIP);
      for (int th=0; th<=360; th+=30)
      {
         Canopy(th, ph);
         Canopy(th, ph+30);
      }
      glEnd();
   }
   glPopMatrix();

   glColor3f(1,1,1);
   glLightModeli(GL_LIGHT_MODEL_TWO_SIDE, 1);
   if (ntex)
   {
      glEnable(GL_TEXTURE_2D);
      glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
      glBindTexture(GL_TEXTURE_2D, texture[TEX_PLANE]);
   }
   glBegin(GL_TRIANGLES);
   glNormal3d(0, 1, 0);
   glTexCoord2f(0,0); glVertex3d(wing, 0.0,  wid);
   glTexCoord2f(1,0); glVertex3d(tail, 0.0,  wid);
   glTexCoord2f(1,1); glVertex3d(tail, 0.0,  0.5);
   glNormal3d(0, 1, 0);
   glTexCoord2f(1,1); glVertex3d(tail, 0.0, -0.5);
   glTexCoord2f(1,0); glVertex3d(tail, 0.0, -wid);
   glTexCoord2f(0,0); glVertex3d(wing, 0.0, -wid);
   glNormal3d(0, 0, 1);
   glTexCoord2f(0,0); glVertex3d(strk, wid, 0.0);
   glTexCoord2f(0,1); glVertex3d(tail, 0.3, 0.0);
   glTexCoord2f(1,0); glVertex3d(tail, wid, 0.0);
   glEnd();
   if (ntex) glDisable(GL_TEXTURE_2D);
   glLightModeli(GL_LIGHT_MODEL_TWO_SIDE, 0);

   glPopMatrix();
}



/* ── bus ───────────────────────────────────────────────────────── */

static void Box_V(double x0, double x1, double y0, double y1, double z0, double z1)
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

static void Wheel(double cx, double cy, double cz, double r, double ri, double hw)
{
   glColor3f(0.18, 0.18, 0.18);
   glBegin(GL_QUAD_STRIP);
   for (int a = 0; a <= 360; a += 20)
   {
      glNormal3d(0, Cos(a), Sin(a));
      glVertex3d(cx-hw, cy+r*Cos(a), cz+r*Sin(a));
      glVertex3d(cx+hw, cy+r*Cos(a), cz+r*Sin(a));
   }
   glEnd();

   for (int side = -1; side <= 1; side += 2)
   {
      double xs = cx + side*hw;
      glNormal3d(side, 0, 0);
      glColor3f(0.48, 0.48, 0.52);
      glBegin(GL_QUAD_STRIP);
      for (int a = 0; a <= 360; a += 20)
      {
         if (side > 0) {
            glVertex3d(xs, cy+r*Cos(a),  cz+r*Sin(a));
            glVertex3d(xs, cy+ri*Cos(a), cz+ri*Sin(a));
         } else {
            glVertex3d(xs, cy+ri*Cos(a), cz+ri*Sin(a));
            glVertex3d(xs, cy+r*Cos(a),  cz+r*Sin(a));
         }
      }
      glEnd();
      glNormal3d(side, 0, 0);
      glColor3f(0.68, 0.68, 0.70);
      glBegin(GL_TRIANGLE_FAN);
      glVertex3d(xs, cy, cz);
      for (int a = 0; a <= 360; a += 20)
         glVertex3d(xs, cy+ri*Cos(a), cz+ri*Sin(a));
      glEnd();
   }
}

void bus(double x, double y, double z, double s)
{
   //disc_table[n_disc++] = (Disc){x, y, 1.5*s};

   glPushMatrix();
   glTranslated(x, y, z);
   glScaled(s, s, s);

   glDisable(GL_TEXTURE_2D);

   const double BX  = 0.24;
   const double BY  = 1.02;
   const double BZ0 = 0.20;
   const double BZ1 = 0.74;
   const double WR  = 0.16;
   const double WRI = 0.07;
   const double WHW = 0.06;

   glColor3f(0.95, 0.95, 0.92);
   Box_V(-BX, +BX, -BY, +BY, BZ0, BZ1);

   glEnable(GL_POLYGON_OFFSET_FILL);
   glPolygonOffset(-1, -1);
   glColor3f(0.18, 0.44, 0.78);
   double SZ0 = 0.36, SZ1 = 0.50;
   glBegin(GL_QUADS);
   glNormal3d(-1, 0, 0); glVertex3d(-BX,-BY,SZ0); glVertex3d(-BX,+BY,SZ0); glVertex3d(-BX,+BY,SZ1); glVertex3d(-BX,-BY,SZ1);
   glNormal3d(+1, 0, 0); glVertex3d(+BX,+BY,SZ0); glVertex3d(+BX,-BY,SZ0); glVertex3d(+BX,-BY,SZ1); glVertex3d(+BX,+BY,SZ1);
   glNormal3d( 0,+1, 0); glVertex3d(-BX,+BY,SZ0); glVertex3d(+BX,+BY,SZ0); glVertex3d(+BX,+BY,SZ1); glVertex3d(-BX,+BY,SZ1);
   glNormal3d( 0,-1, 0); glVertex3d(+BX,-BY,SZ0); glVertex3d(-BX,-BY,SZ0); glVertex3d(-BX,-BY,SZ1); glVertex3d(+BX,-BY,SZ1);
   glEnd();
   glDisable(GL_POLYGON_OFFSET_FILL);

   glColor3f(0.76, 0.76, 0.76);
   Box_V(-BX-0.01, +BX+0.01, -BY+0.04, +BY-0.04, BZ1, BZ1+0.04);

   glColor3f(0.22, 0.22, 0.22);
   Box_V(-BX+0.02, +BX-0.02, +BY, +BY+0.03, BZ0, BZ0+0.14);
   Box_V(-BX+0.02, +BX-0.02, -BY-0.03, -BY, BZ0, BZ0+0.14);

   glEnable(GL_POLYGON_OFFSET_FILL);
   glPolygonOffset(-1, -1);
   glColor3f(0.08, 0.12, 0.20);

   double wz0 = 0.53, wz1 = 0.70;
   for (int i = 0; i < 5; i++)
   {
      double ya = -0.76 + i * 0.28;
      double yb =  ya   + 0.22;
      glBegin(GL_QUADS);
      glNormal3d(-1, 0, 0);
      glVertex3d(-BX,ya,wz0); glVertex3d(-BX,yb,wz0); glVertex3d(-BX,yb,wz1); glVertex3d(-BX,ya,wz1);
      glNormal3d(+1, 0, 0);
      glVertex3d(+BX,yb,wz0); glVertex3d(+BX,ya,wz0); glVertex3d(+BX,ya,wz1); glVertex3d(+BX,yb,wz1);
      glEnd();
   }

   glNormal3d(0, +1, 0);
   glBegin(GL_QUADS);
   glVertex3d(-BX+0.04,+BY,0.36); glVertex3d(+BX-0.04,+BY,0.36);
   glVertex3d(+BX-0.04,+BY,0.70); glVertex3d(-BX+0.04,+BY,0.70);
   glEnd();

   glNormal3d(0, -1, 0);
   glBegin(GL_QUADS);
   glVertex3d(+BX-0.04,-BY,0.44); glVertex3d(-BX+0.04,-BY,0.44);
   glVertex3d(-BX+0.04,-BY,0.68); glVertex3d(+BX-0.04,-BY,0.68);
   glEnd();

   glNormal3d(0, +1, 0);
   glColor3f(0.05, 0.05, 0.08);
   glBegin(GL_QUADS);
   glVertex3d(-BX+0.06,+BY,0.70); glVertex3d(+BX-0.06,+BY,0.70);
   glVertex3d(+BX-0.06,+BY,BZ1);  glVertex3d(-BX+0.06,+BY,BZ1);
   glEnd();

   glDisable(GL_POLYGON_OFFSET_FILL);

   glNormal3d(0, +1, 0);
   glColor3f(0.96, 0.96, 0.82);
   glBegin(GL_QUADS);
   glVertex3d(-BX+0.02,+BY,BZ0+0.04); glVertex3d(-0.06,+BY,BZ0+0.04);
   glVertex3d(-0.06,   +BY,BZ0+0.13); glVertex3d(-BX+0.02,+BY,BZ0+0.13);
   glVertex3d(+0.06,   +BY,BZ0+0.04); glVertex3d(+BX-0.02,+BY,BZ0+0.04);
   glVertex3d(+BX-0.02,+BY,BZ0+0.13); glVertex3d(+0.06,   +BY,BZ0+0.13);
   glEnd();

   glNormal3d(0, -1, 0);
   glColor3f(0.82, 0.04, 0.04);
   glBegin(GL_QUADS);
   glVertex3d(-BX+0.02,-BY,BZ0+0.04); glVertex3d(-0.06,-BY,BZ0+0.04);
   glVertex3d(-0.06,   -BY,BZ0+0.13); glVertex3d(-BX+0.02,-BY,BZ0+0.13);
   glVertex3d(+0.06,   -BY,BZ0+0.04); glVertex3d(+BX-0.02,-BY,BZ0+0.04);
   glVertex3d(+BX-0.02,-BY,BZ0+0.13); glVertex3d(+0.06,   -BY,BZ0+0.13);
   glEnd();

   double wcx = BX + WHW;
   Wheel(-wcx, +0.70, WR, WR, WRI, WHW);
   Wheel(+wcx, +0.70, WR, WR, WRI, WHW);
   Wheel(-wcx, -0.70, WR, WR, WRI, WHW);
   Wheel(+wcx, -0.70, WR, WR, WRI, WHW);

   glPopMatrix();
}

/* ── boat ──────────────────────────────────────────────────────── */

void boat(double x, double y, double z, double s)
{
   const double L  = 0.50;
   const double W  = 0.20;
   const double LB = 0.44;
   const double WB = 0.09;
   const double HT = 0.12;

   bound_table[n_bound++] = (Bound){.type=1, .wx=(float)x, .wy=(float)y, .th=0.0f,
                                    .n=8,
                                    .vx={-(float)L*s, -(float)L*0.75*s, 0.0f*s,       (float)L*0.75*s, (float)L*s, (float)L*0.75*s, 0.0f*s,     -(float)L*0.75*s},
                                    .vy={0.0f*s,      -(float)W*0.75*s, -(float)W*s, -(float)W*0.75*s, 0.0f*s,     (float)W*0.75*s, (float)W*s, (float)W*0.75*s}};

   glPushMatrix();
   glTranslated(x, y, z);
   glScaled(s, s, s);

   glDisable(GL_TEXTURE_2D);

   glColor3f(0.38, 0.22, 0.07);
   glBegin(GL_QUAD_STRIP);
   for (int th = 0; th <= 360; th += 20)
   {
      glNormal3f(Cos(th), Sin(th), 0);
      glVertex3d( L*Cos(th),  W*Sin(th), HT);
      glVertex3d(LB*Cos(th), WB*Sin(th),  0);
   }
   glEnd();

   glColor3f(0.26, 0.14, 0.04);
   glNormal3f(0, 0, -1);
   glBegin(GL_TRIANGLE_FAN);
   glVertex3d(0, 0, 0);
   for (int th = 0; th <= 360; th += 20)
      glVertex3d(LB*Cos(th), WB*Sin(th), 0);
   glEnd();

   glColor3f(0.60, 0.42, 0.16);
   glNormal3f(0, 0, +1);
   glBegin(GL_TRIANGLE_FAN);
   glVertex3d(0, 0, HT);
   for (int th = 0; th <= 360; th += 20)
      glVertex3d((L-0.05)*Cos(th), (W-0.04)*Sin(th), HT);
   glEnd();

   const double MAST_TOP = HT + 0.55;
   glColor3f(0.42, 0.28, 0.10);
   glBegin(GL_QUAD_STRIP);
   for (int th = 0; th <= 360; th += 30)
   {
      glNormal3f(Cos(th), Sin(th), 0);
      glVertex3d(0.013*Cos(th), 0.013*Sin(th), HT);
      glVertex3d(0.013*Cos(th), 0.013*Sin(th), MAST_TOP);
   }
   glEnd();

   glColor3f(0.96, 0.95, 0.88);
   glBegin(GL_TRIANGLES);
   glNormal3f(+1, 0, 0);
   glVertex3d(0,    0,    MAST_TOP);
   glVertex3d(0,    0,    HT + 0.05);
   glVertex3d(0,    0.34, HT + 0.22);
   glNormal3f(-1, 0, 0);
   glVertex3d(0,    0.34, HT + 0.22);
   glVertex3d(0,    0,    HT + 0.05);
   glVertex3d(0,    0,    MAST_TOP);
   glEnd();

   glPopMatrix();
}
#include "../objects.h"

/* ================================================================
 *  constructions.c — house, fence, bridge, busstop 
 * ================================================================ */

/* ── house ─────────────────────────────────────────────────────── */

void house(double x, double y, double z, double dx, double dy, double dz, double th)
{
   bound_table[n_bound++] = (Bound){.type=1, .wx=(float)x, .wy=(float)y, .th=(float)th,
                                    .n=4,
                                    .vx={-(float)dx,(float)dx,(float)dx,-(float)dx},
                                    .vy={-(float)dy,-(float)dy,(float)dy,(float)dy}};

   glPushMatrix();
   glTranslated(x,y,z);
   glRotated(th,0,0,1);
   glScaled(dx,dy,dz);

   //  Walls — brick texture
   if (ntex)
   {
      glEnable(GL_TEXTURE_2D);
      glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
      glBindTexture(GL_TEXTURE_2D, texture[TEX_BRICK]);
   }
   glBegin(GL_QUADS);
   glColor3f(1,1,1);
   //  Right wall
   glNormal3f(+1, 0, 0);
   glTexCoord2f(0,1); glVertex3f(+1,-1,2);
   glTexCoord2f(0,0); glVertex3f(+1,-1,0);
   glTexCoord2f(1,0); glVertex3f(+1,+1,0);
   glTexCoord2f(1,1); glVertex3f(+1,+1,2);
   //  Left wall
   glNormal3f(-1, 0, 0);
   glTexCoord2f(0,0); glVertex3f(-1,-1,0);
   glTexCoord2f(0,1); glVertex3f(-1,-1,2);
   glTexCoord2f(1,1); glVertex3f(-1,+1,2);
   glTexCoord2f(1,0); glVertex3f(-1,+1,0);
   //  Back wall
   glNormal3f(0, +1, 0);
   glTexCoord2f(0,1); glVertex3f(-1,+1,2);
   glTexCoord2f(1,1); glVertex3f(+1,+1,2);
   glTexCoord2f(1,0); glVertex3f(+1,+1,0);
   glTexCoord2f(0,0); glVertex3f(-1,+1,0);
   //  Front wall
   glNormal3f(0, -1, 0);
   glTexCoord2f(0,1); glVertex3f(-1,-1,2);
   glTexCoord2f(1,1); glVertex3f(+1,-1,2);
   glTexCoord2f(1,0); glVertex3f(+1,-1,0);
   glTexCoord2f(0,0); glVertex3f(-1,-1,0);
   glEnd();
   if (ntex) glDisable(GL_TEXTURE_2D);

   //  Door and window sit on the front face — offset to avoid z-fighting
   glEnable(GL_POLYGON_OFFSET_FILL);
   glPolygonOffset(-1, -1);

   //  Door — wood texture
   if (ntex)
   {
      glEnable(GL_TEXTURE_2D);
      glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
      glBindTexture(GL_TEXTURE_2D, texture[TEX_WOOD]);
   }
   glBegin(GL_QUADS);
   glColor3f(1,1,1);
   glNormal3f(0,-1,0);
   glTexCoord2f(0,1); glVertex3f(-0.6,-1,1);
   glTexCoord2f(1,1); glVertex3f( 0.1,-1,1);
   glTexCoord2f(1,0); glVertex3f( 0.1,-1,0);
   glTexCoord2f(0,0); glVertex3f(-0.6,-1,0);
   glEnd();
   if (ntex) glDisable(GL_TEXTURE_2D);

   //  Window — window texture
   if (ntex)
   {
      glEnable(GL_TEXTURE_2D);
      glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
      glBindTexture(GL_TEXTURE_2D, texture[TEX_WINDOW]);
   }
   glBegin(GL_QUADS);
   glColor3f(1,1,1);
   glNormal3f(0,-1,0);
   glTexCoord2f(0,1); glVertex3f(0.3,-1,1.6);
   glTexCoord2f(1,1); glVertex3f(0.7,-1,1.6);
   glTexCoord2f(1,0); glVertex3f(0.7,-1,1.2);
   glTexCoord2f(0,0); glVertex3f(0.3,-1,1.2);
   glEnd();
   if (ntex) glDisable(GL_TEXTURE_2D);

   glDisable(GL_POLYGON_OFFSET_FILL);

   //  Roof — wood texture
   if (ntex)
   {
      glEnable(GL_TEXTURE_2D);
      glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
      glBindTexture(GL_TEXTURE_2D, texture[TEX_WOOD]);
   }
   glBegin(GL_TRIANGLES);
   glColor3f(1,1,1);
   glNormal3f( 1, 0, 1);
   glTexCoord2f(0.5,1); glVertex3f( 0, 0,3);
   glTexCoord2f(0,0);   glVertex3f( 1, 1,2);
   glTexCoord2f(1,0);   glVertex3f( 1,-1,2);

   glNormal3f(-1, 0, 1);
   glTexCoord2f(0.5,1); glVertex3f( 0, 0,3);
   glTexCoord2f(0,0);   glVertex3f(-1, 1,2);
   glTexCoord2f(1,0);   glVertex3f(-1,-1,2);

   glNormal3f(0, -1, 1);
   glTexCoord2f(0.5,1); glVertex3f( 0, 0,3);
   glTexCoord2f(0,0);   glVertex3f( 1,-1,2);
   glTexCoord2f(1,0);   glVertex3f(-1,-1,2);

   glNormal3f(0, +1, 1);
   glTexCoord2f(0.5,1); glVertex3f( 0, 0,3);
   glTexCoord2f(0,0);   glVertex3f( 1, 1,2);
   glTexCoord2f(1,0);   glVertex3f(-1, 1,2);
   glEnd();
   if (ntex) glDisable(GL_TEXTURE_2D);

   glPopMatrix();
}

/* ── fence ─────────────────────────────────────────────────────── */

#define POST_W  0.025
#define POST_H  0.28
#define RAIL_RH 0.022
#define RAIL_RD 0.014
#define MAX_SP  0.30

static void Post(double x, double y, double z)
{
   double pw = POST_W, ph = POST_H;

   glBegin(GL_QUADS);
   glNormal3d( 0, -1, 0);
   glVertex3d(x-pw,y-pw,z);    glVertex3d(x+pw,y-pw,z);    glVertex3d(x+pw,y-pw,z+ph); glVertex3d(x-pw,y-pw,z+ph);
   glNormal3d( 0, +1, 0);
   glVertex3d(x+pw,y+pw,z);    glVertex3d(x-pw,y+pw,z);    glVertex3d(x-pw,y+pw,z+ph); glVertex3d(x+pw,y+pw,z+ph);
   glNormal3d(-1,  0, 0);
   glVertex3d(x-pw,y+pw,z);    glVertex3d(x-pw,y-pw,z);    glVertex3d(x-pw,y-pw,z+ph); glVertex3d(x-pw,y+pw,z+ph);
   glNormal3d(+1,  0, 0);
   glVertex3d(x+pw,y-pw,z);    glVertex3d(x+pw,y+pw,z);    glVertex3d(x+pw,y+pw,z+ph); glVertex3d(x+pw,y-pw,z+ph);
   glNormal3d( 0,  0, +1);
   glVertex3d(x-pw,y-pw,z+ph); glVertex3d(x+pw,y-pw,z+ph); glVertex3d(x+pw,y+pw,z+ph); glVertex3d(x-pw,y+pw,z+ph);
   glEnd();
}

static void XRail(double xa, double xb, double yc, double z)
{
   double rh = RAIL_RH, rd = RAIL_RD;
   glBegin(GL_QUADS);
   glNormal3d(0, 0, +1);
   glVertex3d(xa,yc-rd,z+rh); glVertex3d(xb,yc-rd,z+rh); glVertex3d(xb,yc+rd,z+rh); glVertex3d(xa,yc+rd,z+rh);
   glNormal3d(0, 0, -1);
   glVertex3d(xa,yc+rd,z-rh); glVertex3d(xb,yc+rd,z-rh); glVertex3d(xb,yc-rd,z-rh); glVertex3d(xa,yc-rd,z-rh);
   glNormal3d(0, -1, 0);
   glVertex3d(xa,yc-rd,z-rh); glVertex3d(xb,yc-rd,z-rh); glVertex3d(xb,yc-rd,z+rh); glVertex3d(xa,yc-rd,z+rh);
   glNormal3d(0, +1, 0);
   glVertex3d(xb,yc+rd,z-rh); glVertex3d(xa,yc+rd,z-rh); glVertex3d(xa,yc+rd,z+rh); glVertex3d(xb,yc+rd,z+rh);
   glNormal3d(-1, 0, 0);
   glVertex3d(xa,yc+rd,z-rh); glVertex3d(xa,yc-rd,z-rh); glVertex3d(xa,yc-rd,z+rh); glVertex3d(xa,yc+rd,z+rh);
   glNormal3d(+1, 0, 0);
   glVertex3d(xb,yc-rd,z-rh); glVertex3d(xb,yc+rd,z-rh); glVertex3d(xb,yc+rd,z+rh); glVertex3d(xb,yc-rd,z+rh);
   glEnd();
}

static void YRail(double xc, double ya, double yb, double z)
{
   double rh = RAIL_RH, rd = RAIL_RD;
   glBegin(GL_QUADS);
   glNormal3d(0, 0, +1);
   glVertex3d(xc-rd,ya,z+rh); glVertex3d(xc+rd,ya,z+rh); glVertex3d(xc+rd,yb,z+rh); glVertex3d(xc-rd,yb,z+rh);
   glNormal3d(0, 0, -1);
   glVertex3d(xc+rd,ya,z-rh); glVertex3d(xc-rd,ya,z-rh); glVertex3d(xc-rd,yb,z-rh); glVertex3d(xc+rd,yb,z-rh);
   glNormal3d(-1, 0, 0);
   glVertex3d(xc-rd,yb,z-rh); glVertex3d(xc-rd,ya,z-rh); glVertex3d(xc-rd,ya,z+rh); glVertex3d(xc-rd,yb,z+rh);
   glNormal3d(+1, 0, 0);
   glVertex3d(xc+rd,ya,z-rh); glVertex3d(xc+rd,yb,z-rh); glVertex3d(xc+rd,yb,z+rh); glVertex3d(xc+rd,ya,z+rh);
   glNormal3d(0, -1, 0);
   glVertex3d(xc+rd,ya,z-rh); glVertex3d(xc-rd,ya,z-rh); glVertex3d(xc-rd,ya,z+rh); glVertex3d(xc+rd,ya,z+rh);
   glNormal3d(0, +1, 0);
   glVertex3d(xc-rd,yb,z-rh); glVertex3d(xc+rd,yb,z-rh); glVertex3d(xc+rd,yb,z+rh); glVertex3d(xc-rd,yb,z+rh);
   glEnd();
}

void fence(double cx, double cy, double cz, double hx, double hy, double th)
{
   bound_table[n_bound++] = (Bound){.type=1, .wx=(float)cx, .wy=(float)cy, .th=(float)th,
                                 .n=4,
                                 .vx={-(float)hx,(float)hx,(float)hx,-(float)hx},
                                 .vy={-(float)hy,-(float)hy,(float)hy,(float)hy}};

   glPushMatrix();
   glTranslated(cx, cy, cz);
   glRotated(th, 0, 0, 1);                              
   glDisable(GL_TEXTURE_2D);

   glColor3f(0.56, 0.43, 0.22);

   double z  = 0;
   double zL = POST_H * 0.33;
   double zU = POST_H * 0.70;

   int nx = (int)((2.0*hx + MAX_SP - 0.001) / MAX_SP);
   int ny = (int)((2.0*hy + MAX_SP - 0.001) / MAX_SP);

   double x0 = -hx, x1 = hx;
   double y0 = -hy, y1 = hy;
   double dx = 2.0*hx / nx;
   double dy = 2.0*hy / ny;

   for (int i = 0; i <= nx; i++)
   {
      double px = x0 + dx*i;
      Post(px, y0, z);
      if (i < nx) { XRail(px, px+dx, y0, zL); XRail(px, px+dx, y0, zU); }
   }

   for (int i = 0; i <= nx; i++)
   {
      double px = x1 - dx*i;
      Post(px, y1, z);
      if (i < nx) { XRail(px, px-dx, y1, zL); XRail(px, px-dx, y1, zU); }
   }

   for (int i = 0; i <= ny; i++)
   {
      double py = y0 + dy*i;
      Post(x1, py, z);
      if (i < ny) { YRail(x1, py, py+dy, zL); YRail(x1, py, py+dy, zU); }
   }

   for (int i = 0; i <= ny; i++)
   {
      double py = y1 - dy*i;
      Post(x0, py, z);
      if (i < ny) { YRail(x0, py, py-dy, zL); YRail(x0, py, py-dy, zU); }
   }
   glPopMatrix();
}

/* ── bridge ────────────────────────────────────────────────────── */

static void ArchFace(double x, double Ry, double Rz, double ry, double rz, int flipWinding)
{
   glNormal3d(flipWinding ? -1 : 1, 0, 0);
   glBegin(GL_QUAD_STRIP);
   for (int th = 0; th <= 180; th += 10)
   {
      if (!flipWinding)
      {
         glVertex3d(x, Ry*Cos(th), Rz*Sin(th));
         glVertex3d(x, ry*Cos(th), rz*Sin(th));
      }
      else
      {
         glVertex3d(x, ry*Cos(th), rz*Sin(th));
         glVertex3d(x, Ry*Cos(th), Rz*Sin(th));
      }
   }
   glEnd();
}

void bridge(double x, double y, double z, double s)
{
   const double Ry_OUT = 0.34;
   const double Ry_IN  = 0.32;
   const double Rz_OUT = 0.16;
   const double Rz_IN  = 0.12;
   const double HW     = 0.30;
   const double WL     = 0.34;
   const double DTOP   = Rz_OUT + 0.03;
   const double RL     = 0.03;
   const double RS     = 0.02;
   const double RAMP_LEN = 0.20;

   glPushMatrix();
   glTranslated(x, y, z);
   glScaled(s, s, s);

   glDisable(GL_TEXTURE_2D);

   glColor3f(0.72, 0.66, 0.56);

   ArchFace(+HW, Ry_OUT, Rz_OUT, Ry_IN, Rz_IN, 0);
   ArchFace(-HW, Ry_OUT, Rz_OUT, Ry_IN, Rz_IN, 1);

   glBegin(GL_QUAD_STRIP);
   for (int th = 0; th <= 180; th += 10)
   {
      glNormal3d(0, -Ry_IN*Cos(th), -Rz_IN*Sin(th));
      glVertex3d(+HW, Ry_IN*Cos(th), Rz_IN*Sin(th));
      glVertex3d(-HW, Ry_IN*Cos(th), Rz_IN*Sin(th));
   }
   glEnd();

   glBegin(GL_QUAD_STRIP);
   for (int th = 0; th <= 180; th += 10)
   {
      glNormal3d(0, Ry_OUT*Cos(th), Rz_OUT*Sin(th));
      glVertex3d(-HW, Ry_OUT*Cos(th), Rz_OUT*Sin(th));
      glVertex3d(+HW, Ry_OUT*Cos(th), Rz_OUT*Sin(th));
   }
   glEnd();

   for (int side = -1; side <= 1; side += 2)
   {
      double xs = side * HW;
      glNormal3d(side, 0, 0);
      glBegin(GL_TRIANGLE_STRIP);
      for (int th = 0; th <= 180; th += 10)
      {
         double yp = Ry_OUT * Cos(th);
         double zp = Rz_OUT * Sin(th);
         if (side > 0)
         {
            glVertex3d(xs, yp, zp);
            glVertex3d(xs, yp, DTOP);
         }
         else
         {
            glVertex3d(xs, yp, DTOP);
            glVertex3d(xs, yp, zp);
         }
      }
      glEnd();
   }

   for (int side = -1; side <= 1; side += 2)
   {
      double ya = side * Ry_OUT;
      double yb = side * WL;

      for (int xs_side = -1; xs_side <= 1; xs_side += 2)
      {
         double xs = xs_side * HW;
         glNormal3d(xs_side, 0, 0);
         glBegin(GL_QUADS);
         if (xs_side > 0)
         {
            glVertex3d(xs, ya, 0);    glVertex3d(xs, yb, 0);
            glVertex3d(xs, yb, DTOP); glVertex3d(xs, ya, DTOP);
         }
         else
         {
            glVertex3d(xs, yb, 0);    glVertex3d(xs, ya, 0);
            glVertex3d(xs, ya, DTOP); glVertex3d(xs, yb, DTOP);
         }
         glEnd();
      }

      glNormal3d(0, side, 0);
      glBegin(GL_QUADS);
      if (side > 0)
      {
         glVertex3d(+HW, yb, 0);    glVertex3d(-HW, yb, 0);
         glVertex3d(-HW, yb, DTOP); glVertex3d(+HW, yb, DTOP);
      }
      else
      {
         glVertex3d(-HW, yb, 0);    glVertex3d(+HW, yb, 0);
         glVertex3d(+HW, yb, DTOP); glVertex3d(-HW, yb, DTOP);
      }
      glEnd();

      glNormal3d(0, 0, -1);
      glBegin(GL_QUADS);
      glVertex3d(-HW, ya, 0); glVertex3d(+HW, ya, 0);
      glVertex3d(+HW, yb, 0); glVertex3d(-HW, yb, 0);
      glEnd();
   }

   glColor3f(0.52, 0.52, 0.52);
   glNormal3d(0, 0, +1);
   glBegin(GL_QUADS);
   glVertex3d(-HW, -WL, DTOP); glVertex3d(+HW, -WL, DTOP);
   glVertex3d(+HW, +WL, DTOP); glVertex3d(-HW, +WL, DTOP);
   glEnd();
   glColor3f(0.65, 0.60, 0.52);
   glNormal3d(0, 0, -1);
   glBegin(GL_QUADS);
   glVertex3d(+HW, -WL, Rz_OUT); glVertex3d(-HW, -WL, Rz_OUT);
   glVertex3d(-HW, +WL, Rz_OUT); glVertex3d(+HW, +WL, Rz_OUT);
   glEnd();

   glColor3f(0.68, 0.62, 0.52);
   for (int side = -1; side <= 1; side += 2)
   {
      double xout = side * HW;
      double xin  = side * (HW - 2*RS);
      double rtop = DTOP + RL;

      glBegin(GL_QUADS);
      glNormal3d(0, 0, +1);
      glVertex3d(xout, -WL, rtop); glVertex3d(xin, -WL, rtop);
      glVertex3d(xin,  +WL, rtop); glVertex3d(xout, +WL, rtop);
      glNormal3d(side, 0, 0);
      glVertex3d(xout, -WL, DTOP); glVertex3d(xout, +WL, DTOP);
      glVertex3d(xout, +WL, rtop); glVertex3d(xout, -WL, rtop);
      glNormal3d(-side, 0, 0);
      glVertex3d(xin, +WL, DTOP); glVertex3d(xin, -WL, DTOP);
      glVertex3d(xin, -WL, rtop); glVertex3d(xin, +WL, rtop);
      glNormal3d(0, -1, 0);
      glVertex3d(xout, -WL, DTOP); glVertex3d(xin, -WL, DTOP);
      glVertex3d(xin,  -WL, rtop); glVertex3d(xout, -WL, rtop);
      glNormal3d(0, +1, 0);
      glVertex3d(xin,  +WL, DTOP); glVertex3d(xout, +WL, DTOP);
      glVertex3d(xout, +WL, rtop); glVertex3d(xin,  +WL, rtop);
      glEnd();
   }

   for (int side = -1; side <= 1; side += 2)
   {
      double ys = side * WL;
      double ye = side * (WL + RAMP_LEN);

      glColor3f(0.52, 0.52, 0.52);
      glNormal3d(0, (double)side * DTOP, RAMP_LEN);
      glBegin(GL_QUADS);
      if (side > 0)
      {
         glVertex3d(-HW, ys, DTOP); glVertex3d(+HW, ys, DTOP);
         glVertex3d(+HW, ye, 0);    glVertex3d(-HW, ye, 0);
      }
      else
      {
         glVertex3d(+HW, ys, DTOP); glVertex3d(-HW, ys, DTOP);
         glVertex3d(-HW, ye, 0);    glVertex3d(+HW, ye, 0);
      }
      glEnd();

      glColor3f(0.72, 0.66, 0.56);
      glBegin(GL_TRIANGLES);
      if (side > 0)
      {
         glNormal3d(+1, 0, 0);
         glVertex3d(+HW, ys, 0);    glVertex3d(+HW, ye, 0);    glVertex3d(+HW, ys, DTOP);
         glNormal3d(-1, 0, 0);
         glVertex3d(-HW, ys, DTOP); glVertex3d(-HW, ye, 0);    glVertex3d(-HW, ys, 0);
      }
      else
      {
         glNormal3d(+1, 0, 0);
         glVertex3d(+HW, ys, DTOP); glVertex3d(+HW, ye, 0);    glVertex3d(+HW, ys, 0);
         glNormal3d(-1, 0, 0);
         glVertex3d(-HW, ys, 0);    glVertex3d(-HW, ye, 0);    glVertex3d(-HW, ys, DTOP);
      }
      glEnd();

      glNormal3d(0, 0, -1);
      glBegin(GL_QUADS);
      glVertex3d(-HW, ys, 0); glVertex3d(+HW, ys, 0);
      glVertex3d(+HW, ye, 0); glVertex3d(-HW, ye, 0);
      glEnd();
   }

   glPopMatrix();
}

/* ── busstop ───────────────────────────────────────────────────── */

static void Box(double x0, double x1, double y0, double y1, double z0, double z1)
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

static void Pole_BS(double r, double z0, double z1)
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

void busstop(double x, double y, double z, double s, double th)
{
   const double SD = 0.52;
   const double SW = 0.62;
   const double SH = 1.82;
   const double WT = 0.04;
   const double CP = 0.030;

   bound_table[n_bound++] = (Bound){.type=1, .wx=(float)x, .wy=(float)y, .th=(float)th,
                                    .n=4,
                                    .vx={-(float)((SW+CP)*s), (float)((SW+CP)*s), (float)((SW+CP)*s), -(float)((SW+CP)*s)},
                                    .vy={-(float)((SD/2+CP)*s), -(float)((SD/2+CP)*s), (float)((SD/2+CP)*s), (float)((SD/2+CP)*s)}};

   glPushMatrix();
   glTranslated(x, y, z);
   glScaled(s, s, s);
   glRotated(th, 0, 0, 1);
   glRotated(90, 0, 0, 1);      /* remap: old +X (back wall) → +Y, old ±Y (sides) → ∓X */
   glTranslated(-SD/2, 0, 0);   /* center shelter on call point */

   glDisable(GL_TEXTURE_2D);

   glColor3f(0.32, 0.32, 0.35);
   Box(-CP, +CP,   -SW-CP, -SW+CP, 0, SH+0.09);
   Box(-CP, +CP,   +SW-CP, +SW+CP, 0, SH+0.09);
   Box(SD-CP,SD+CP,-SW-CP, -SW+CP, 0, SH+0.09);
   Box(SD-CP,SD+CP,+SW-CP, +SW+CP, 0, SH+0.09);

   glColor3f(0.70, 0.86, 0.94);
   Box(SD-WT, SD, -SW+CP, +SW-CP, 0, SH);
   Box(CP, SD-CP, -SW, -SW+WT, SH*0.25, SH);
   Box(CP, SD-CP, +SW-WT, +SW, SH*0.25, SH);
   Box(CP, SD-CP, -SW, -SW+WT, 0, SH*0.20);
   Box(CP, SD-CP, +SW-WT, +SW, 0, SH*0.20);

   glColor3f(0.28, 0.28, 0.30);
   Box(-0.06, SD+0.06, -SW-0.06, +SW+0.06, SH, SH+0.08);

   glColor3f(0.38, 0.38, 0.40);
   glNormal3d(0, 0, -1);
   glBegin(GL_QUADS);
   glVertex3d(-0.06,-SW-0.06,SH); glVertex3d(SD+0.06,-SW-0.06,SH);
   glVertex3d(SD+0.06,+SW+0.06,SH); glVertex3d(-0.06,+SW+0.06,SH);
   glEnd();

   glColor3f(0.58, 0.44, 0.22);
   Box(SD-0.38, SD-WT-0.01, -SW+0.10, +SW-0.10, 0.52, 0.60);
   Box(SD-0.10, SD-WT-0.01, -SW+0.10, +SW-0.10, 0.60, 0.96);
   glColor3f(0.36, 0.26, 0.10);
   Box(SD-0.38, SD-0.32, -SW+0.10, -SW+0.18, 0, 0.52);
   Box(SD-0.38, SD-0.32, +SW-0.18, +SW-0.10, 0, 0.52);

   glPushMatrix();
   glTranslated(SD+CP, SW+CP, 0);

   glColor3f(0.30, 0.30, 0.34);
   Pole_BS(0.024, 0, 2.55);

   glColor3f(0.92, 0.68, 0.04);
   Box(-0.04, +0.04, -0.22, +0.22, 2.10, 2.52);

   glEnable(GL_POLYGON_OFFSET_FILL);
   glPolygonOffset(-1, -1);
   glNormal3d(-1, 0, 0);
   glColor3f(0.06, 0.06, 0.08);
   glBegin(GL_QUADS);
   glVertex3d(-0.04,-0.18,2.20); glVertex3d(-0.04,+0.18,2.20);
   glVertex3d(-0.04,+0.18,2.44); glVertex3d(-0.04,-0.18,2.44);
   glEnd();
   glDisable(GL_POLYGON_OFFSET_FILL);

   glPopMatrix();

   glPopMatrix();
}
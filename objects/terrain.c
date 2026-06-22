#include "../objects.h"
#include <string.h>

/* ================================================================
 *  terrain.c — land, tree, fractaltree, giraffe
 * ================================================================ */

/* ── skybox ────────────────────────────────────────────────────── */

void Sky(double D)
{
   glPushMatrix();
   glScaled(D,D,D);
   glEnable(GL_TEXTURE_2D);
   if (daylight)
      glColor3f(1.0f, 1.0f, 1.0f);
   else
      glColor3f(0.15f, 0.15f, 0.22f);

   glBindTexture(GL_TEXTURE_2D,sky[0]);   /* North: y=-1 */
   glBegin(GL_QUADS);
   glTexCoord2f(0,0); glVertex3f(-1,-1,-1);
   glTexCoord2f(1,0); glVertex3f(+1,-1,-1);
   glTexCoord2f(1,1); glVertex3f(+1,-1,+1);
   glTexCoord2f(0,1); glVertex3f(-1,-1,+1);
   glEnd();

   glBindTexture(GL_TEXTURE_2D,sky[1]);   /* South: y=+1 */
   glBegin(GL_QUADS);
   glTexCoord2f(0,0); glVertex3f(+1,+1,-1);
   glTexCoord2f(1,0); glVertex3f(-1,+1,-1);
   glTexCoord2f(1,1); glVertex3f(-1,+1,+1);
   glTexCoord2f(0,1); glVertex3f(+1,+1,+1);
   glEnd();

   glBindTexture(GL_TEXTURE_2D,sky[2]);   /* East: x=+1 */
   glBegin(GL_QUADS);
   glTexCoord2f(0,0); glVertex3f(+1,-1,-1);
   glTexCoord2f(1,0); glVertex3f(+1,+1,-1);
   glTexCoord2f(1,1); glVertex3f(+1,+1,+1);
   glTexCoord2f(0,1); glVertex3f(+1,-1,+1);
   glEnd();

   glBindTexture(GL_TEXTURE_2D,sky[3]);   /* West: x=-1 */
   glBegin(GL_QUADS);
   glTexCoord2f(0,0); glVertex3f(-1,+1,-1);
   glTexCoord2f(1,0); glVertex3f(-1,-1,-1);
   glTexCoord2f(1,1); glVertex3f(-1,-1,+1);
   glTexCoord2f(0,1); glVertex3f(-1,+1,+1);
   glEnd();

   glBindTexture(GL_TEXTURE_2D,sky[4]);   /* Up: z=+1 */
   glBegin(GL_QUADS);
   glTexCoord2f(0,0); glVertex3f(-1,-1,+1);
   glTexCoord2f(1,0); glVertex3f(+1,-1,+1);
   glTexCoord2f(1,1); glVertex3f(+1,+1,+1);
   glTexCoord2f(0,1); glVertex3f(-1,+1,+1);
   glEnd();

   glBindTexture(GL_TEXTURE_2D,sky[5]);   /* Down: z=-1 */
   glBegin(GL_QUADS);
   glTexCoord2f(0,0); glVertex3f(-1,+1,-1);
   glTexCoord2f(1,0); glVertex3f(+1,+1,-1);
   glTexCoord2f(1,1); glVertex3f(+1,-1,-1);
   glTexCoord2f(0,1); glVertex3f(-1,-1,-1);
   glEnd();

   glDisable(GL_TEXTURE_2D);
   glPopMatrix();
}

/* ── land ──────────────────────────────────────────────────────── */

void land(double dx, double dy, double dz)
{
   glPushMatrix();
   glTranslated(0,0,0);
   glScaled(dx,dy,dz);

   //  Grass — tiled 6x6 to avoid looking over-stretched
   glColor3f(1,1,1);
   glNormal3f(0, 0, 1);
   if (ntex)
   {
      glEnable(GL_TEXTURE_2D);
      glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
      glBindTexture(GL_TEXTURE_2D, texture[TEX_GRASS]);
   }
   glBegin(GL_QUADS);
   glTexCoord2f(0,0); glVertex3f(-1,-1,0);
   glTexCoord2f(6,0); glVertex3f(+1,-1,0);
   glTexCoord2f(6,6); glVertex3f(+1,+1,0);
   glTexCoord2f(0,6); glVertex3f(-1,+1,0);
   glEnd();
   if (ntex) glDisable(GL_TEXTURE_2D);

   //  River and road share z=0 with grass — polygon offset pushes them toward
   //  the viewer so they don't z-fight without disabling depth testing.
   glEnable(GL_POLYGON_OFFSET_FILL);

   //  River — offset -1 to sit above grass
   glPolygonOffset(-1,-1);
   glColor3f(1,1,1);
   if (ntex)
   {
      glEnable(GL_TEXTURE_2D);
      glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
      glBindTexture(GL_TEXTURE_2D, texture[TEX_WATER]);
   }
   glBegin(GL_QUADS);
   glNormal3f(0,0,1);
   glTexCoord2f(0,0); glVertex3f(-1,-0.1,0);
   glTexCoord2f(3,0); glVertex3f(+1,-0.1,0);
   glTexCoord2f(3,1); glVertex3f(+1,+0.1,0);
   glTexCoord2f(0,1); glVertex3f(-1,+0.1,0);
   glEnd();
   if (ntex) glDisable(GL_TEXTURE_2D);

   //  Road — offset -2 to sit above river where they cross
   glPolygonOffset(-2,-2);
   glColor3f(1,1,1);
   if (ntex)
   {
      glEnable(GL_TEXTURE_2D);
      glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
      glBindTexture(GL_TEXTURE_2D, texture[TEX_ROAD]);
   }
   glBegin(GL_QUADS);
   glNormal3f(0,0,1);
   glTexCoord2f(0,0); glVertex3f(-0.1,-1,0);
   glTexCoord2f(1,0); glVertex3f(+0.1,-1,0);
   glTexCoord2f(1,4); glVertex3f(+0.1,+1,0);
   glTexCoord2f(0,4); glVertex3f(-0.1,+1,0);
   glEnd();
   if (ntex) glDisable(GL_TEXTURE_2D);

   glDisable(GL_POLYGON_OFFSET_FILL);
   glPopMatrix();
}

/* ── pond ──────────────────────────────────────────────────────── */

void pond(double x, double y, double z, double rx, double ry)
{
   glPushMatrix();
   glTranslated(x, y, z);

   glColor3f(1, 1, 1);
   glEnable(GL_POLYGON_OFFSET_FILL);
   glPolygonOffset(-1, -1);   /* sit above grass, same level as river */

   if (ntex)
   {
      glEnable(GL_TEXTURE_2D);
      glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
      glBindTexture(GL_TEXTURE_2D, texture[TEX_WATER]);
   }
   glNormal3f(0, 0, 1);
   glBegin(GL_TRIANGLE_FAN);
   glTexCoord2f(0.5f, 0.5f);
   glVertex3d(0, 0, 0);
   for (int a = 0; a <= 360; a += 10)
   {
      glTexCoord2f(0.5f + 0.5f*Cos(a), 0.5f + 0.5f*Sin(a));
      glVertex3d(rx*Cos(a), ry*Sin(a), 0);
   }
   glEnd();
   if (ntex) glDisable(GL_TEXTURE_2D);

   glDisable(GL_POLYGON_OFFSET_FILL);
   glPopMatrix();
}

/* ── tree ──────────────────────────────────────────────────────── */

void tree(double x, double y, double z, double s)
{
   glPushMatrix();
   glTranslated(x,y,z);
   glScaled(s,s,s);

   //  Trunk — bark texture wrapped around a cylinder
   glColor3f(1,1,1);
   if (ntex)
   {
      glEnable(GL_TEXTURE_2D);
      glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
      glBindTexture(GL_TEXTURE_2D, texture[TEX_TRUNK]);
   }
   glBegin(GL_QUAD_STRIP);
   for (int th=0; th<=360; th+=20)
   {
      glNormal3d(Cos(th), Sin(th), 0);
      glTexCoord2f(th/360.0, 0); glVertex3d(0.1*Cos(th), 0.1*Sin(th), 0.0);
      glTexCoord2f(th/360.0, 1); glVertex3d(0.1*Cos(th), 0.1*Sin(th), 1.0);
   }
   glEnd();
   if (ntex) glDisable(GL_TEXTURE_2D);

   //  Leaves — cone fan at top of trunk
   glTranslated(0, 0, 1);
   glColor3f(1,1,1);
   if (ntex)
   {
      glEnable(GL_TEXTURE_2D);
      glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
      glBindTexture(GL_TEXTURE_2D, texture[TEX_LEAF]);
   }
   glBegin(GL_TRIANGLE_FAN);
   glNormal3d(0, 0, 1);
   glTexCoord2f(0.5, 0.5);
   glVertex3d(0, 0, 1);
   for (int th=0; th<=360; th+=20)
   {
      glNormal3d(Cos(th), Sin(th), 0.5);
      glTexCoord2f(0.5+0.5*Cos(th), 0.5+0.5*Sin(th));
      glVertex3d(0.5*Cos(th), 0.5*Sin(th), 0);
   }
   glEnd();
   if (ntex) glDisable(GL_TEXTURE_2D);

   glPopMatrix();
}

/* ── fractaltree ───────────────────────────────────────────────── */

static void Cylinder(double rBase, double rTop, double height)
{
   glBegin(GL_QUAD_STRIP);
   for (int a = 0; a <= 360; a += 20)
   {
      double ca = Cos(a), sa = Sin(a);
      glNormal3d(ca, sa, 0);
      glVertex3d(rBase*ca, rBase*sa, 0);
      glVertex3d(rTop*ca,  rTop*sa,  height);
   }
   glEnd();
}

static void Branch(double len, double radius, int depth)
{
   float t = (float)depth / 4.0f;
   glColor3f(0.25f + 0.20f*t, 0.14f + 0.12f*t, 0.05f);
   Cylinder(radius, radius * 0.65, len);

   glPushMatrix();
   glTranslated(0, 0, len);

   if (depth == 0)
   {
      glColor3f(0.15f, 0.58f, 0.10f);
      glutSolidSphere(len * 0.55, 7, 7);
   }
   else
   {
      for (int i = 0; i < 3; i++)
      {
         glPushMatrix();
         glRotated(i * 120.0, 0, 0, 1);
         glRotated(28.0, 1, 0, 0);
         Branch(len * 0.68, radius * 0.65, depth - 1);
         glPopMatrix();
      }
   }

   glPopMatrix();
}

void fractaltree(double x, double y, double z, double s)
{
   glPushMatrix();
   glTranslated(x, y, z);
   glScaled(s, s, s);

   glDisable(GL_TEXTURE_2D);

   Branch(1.0, 0.08, 4);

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
   glPushMatrix();
   glTranslated(x, y, z);
   glScaled(s, s, s);

   glDisable(GL_TEXTURE_2D);

   const double LEG_H  = 0.55;
   const double BODY_T = 0.20;
   const double BZ     = LEG_H;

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

/* ── L-system plant ────────────────────────────────────────────── */

#define LS_BUFSIZE 65536
static char   ls_src[LS_BUFSIZE];
static char   ls_tmp[LS_BUFSIZE];
static double ls_rstack[512];

static void ls_cylinder(double r0, double r1, double h)
{
   glBegin(GL_QUAD_STRIP);
   for (int a = 0; a <= 360; a += 30)
   {
      glNormal3d(Cos(a), Sin(a), 0);
      glVertex3d(r0*Cos(a), r0*Sin(a), 0);
      glVertex3d(r1*Cos(a), r1*Sin(a), h);
   }
   glEnd();
}

/*
 *  Draw an L-system plant at (x,y,z), overall scale s, initial yaw around Z.
 *  axiom is expanded depth times by replacing every 'F' with rule, then
 *  interpreted by a turtle that starts pointing up (+Z):
 *    F   draw a tapered branch cylinder forward and advance
 *    +   rotate left  by angle degrees (around local Y)
 *    -   rotate right by angle degrees (around local Y)
 *    [   push turtle state
 *    ]   pop turtle state
 *  segLen, angle, and radius are all tunable per call.
 */
void lsystem(double x, double y, double z, double s, double yaw,
             const char* axiom, const char* rule, int depth,
             double segLen, double angle, double radius)
{
   /* Expand axiom: substitute F → rule, depth times */
   strncpy(ls_src, axiom, LS_BUFSIZE-1);
   ls_src[LS_BUFSIZE-1] = '\0';
   for (int iter = 0; iter < depth; iter++)
   {
      int j = 0;
      for (int k = 0; ls_src[k] && j < LS_BUFSIZE-2; k++)
      {
         if (ls_src[k] == 'F')
         {
            for (const char* rp = rule; *rp && j < LS_BUFSIZE-2; rp++)
               ls_tmp[j++] = *rp;
         }
         else
            ls_tmp[j++] = ls_src[k];
      }
      ls_tmp[j] = '\0';
      memcpy(ls_src, ls_tmp, (size_t)j + 1);
   }

   glPushMatrix();
   glTranslated(x, y, z);
   glScaled(s, s, s);
   glRotated(yaw, 0, 0, 1);   /* face the plant in different horizontal directions */
   glDisable(GL_TEXTURE_2D);

   int    rtop = 0;
   double r    = radius;

   for (const char* p = ls_src; *p; p++)
   {
      switch (*p)
      {
         case 'F':
         {
            /* Blend brown (thick trunk) → green (thin tips) by relative radius */
            float blend = (float)(r / radius);
            if (blend > 1.0f) blend = 1.0f;
            glColor3f(0.40f*blend + 0.12f*(1.0f-blend),
                      0.22f*blend + 0.55f*(1.0f-blend),
                      0.05f*blend + 0.08f*(1.0f-blend));
            ls_cylinder(r, r * 0.80, segLen);
            glTranslated(0, 0, segLen);
            r *= 0.80;
            /* Leaf cluster: this F is the last in its branch */
            if (*(p+1) == ']' || *(p+1) == '\0')
            {
               glColor3f(0.12f, 0.58f, 0.12f);
               glutSolidSphere(segLen * 0.45, 5, 5);
            }
            break;
         }
         case '+': glRotated(+angle, 0, 1, 0); break;
         case '-': glRotated(-angle, 0, 1, 0); break;
         case '[':
            glPushMatrix();
            ls_rstack[rtop++] = r;
            break;
         case ']':
            glPopMatrix();
            if (rtop > 0) r = ls_rstack[--rtop];
            break;
      }
   }

   glPopMatrix();
}
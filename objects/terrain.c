#include "../objects.h"
#include <string.h>

/* ================================================================
 *  terrain.c — land, tree, fractaltree, L-system plant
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
   bound_table[n_bound++] = (Bound){.type=0, .wx=(float)x, .wy=(float)y, .r=(float)(0.1*s)};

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

// Use icosahedron as tree top (code used from ex13)
typedef struct {float x,y,z;} vtx;
typedef struct {int A,B,C;} tri;

static const int N = 20;
static const tri idx[] = {
   { 2, 1, 0}, { 3, 2, 0}, { 4, 3, 0}, { 5, 4, 0}, { 1, 5, 0},
   {11, 6, 7}, {11, 7, 8}, {11, 8, 9}, {11, 9,10}, {11,10, 6},
   { 1, 2, 6}, { 2, 3, 7}, { 3, 4, 8}, { 4, 5, 9}, { 5, 1,10},
   { 2, 7, 6}, { 3, 8, 7}, { 4, 9, 8}, { 5,10, 9}, { 1, 6,10}
};
static const vtx xyz[] = {
   { 0.000, 0.000, 1.000}, { 0.894, 0.000, 0.447}, { 0.276, 0.851, 0.447},
   {-0.724, 0.526, 0.447}, {-0.724,-0.526, 0.447}, { 0.276,-0.851, 0.447},
   { 0.724, 0.526,-0.447}, {-0.276, 0.851,-0.447}, {-0.894, 0.000,-0.447},
   {-0.276,-0.851,-0.447}, { 0.724,-0.526,-0.447}, { 0.000, 0.000,-1.000}
};

static void triangle(vtx A, vtx B, vtx C)
{
   float dx0=A.x-B.x, dy0=A.y-B.y, dz0=A.z-B.z;
   float dx1=C.x-A.x, dy1=C.y-A.y, dz1=C.z-A.z;
   float Nx=dy0*dz1-dy1*dz0, Ny=dz0*dx1-dz1*dx0, Nz=dx0*dy1-dx1*dy0;
   glNormal3f(Nx,Ny,Nz);
   glBegin(GL_TRIANGLES);
   glTexCoord2f(0.5f+0.5f*A.x, 0.5f+0.5f*A.y); glVertex3f(A.x,A.y,A.z);
   glTexCoord2f(0.5f+0.5f*B.x, 0.5f+0.5f*B.y); glVertex3f(B.x,B.y,B.z);
   glTexCoord2f(0.5f+0.5f*C.x, 0.5f+0.5f*C.y); glVertex3f(C.x,C.y,C.z);
   glEnd();
}

static void Icosahedron(float s)
{
   glPushMatrix();
   glScalef(s,s,s);
   for (int i=0; i<N; i++)
      triangle(xyz[idx[i].A], xyz[idx[i].B], xyz[idx[i].C]);
   glPopMatrix();
}

// Branch segment is a truncated cone/frustum
static void Segment(double rBase, double rTop, double height)
{
   glBegin(GL_QUAD_STRIP);
   for (int a = 0; a <= 360; a += 20)
   {
      double ca = Cos(a), sa = Sin(a);
      glNormal3d(height*ca, height*sa, rBase-rTop);   // perpendicular to slant
      glTexCoord2f(a/360.0f, 0); glVertex3d(rBase*ca, rBase*sa, 0);
      glTexCoord2f(a/360.0f, 1); glVertex3d(rTop*ca,  rTop*sa,  height);
   }
   glEnd();
}

// No need of requiring tree depth
static void Branch(double len, double radius)
{
   float t = len / 0.8; // color blend
   glColor3f(0.25f + 0.20f*t, 0.14f + 0.12f*t, 0.05f);
   if (ntex)
   {
      glEnable(GL_TEXTURE_2D);
      glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
      glBindTexture(GL_TEXTURE_2D, texture[TEX_TRUNK]);
   }
   Segment(radius, radius * 0.65, len);
   if (ntex) glDisable(GL_TEXTURE_2D);

   glPushMatrix();
   glTranslated(0, 0, len);

   if (len < 0.1) // Stop growing, start drawing tree top
   {
      glColor3f(0.15f, 0.58f, 0.10f);
      if (ntex)
      {
         glEnable(GL_TEXTURE_2D);
         glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
         glBindTexture(GL_TEXTURE_2D, texture[TEX_LEAF]);
      }
      Icosahedron(len*0.55);
      if (ntex) glDisable(GL_TEXTURE_2D);
   }
   else
   {
      for (int i = 0; i < 3; i++)   // 3 branches
      {
         glPushMatrix();
         glRotated(i * 120.0, 0, 0, 1);
         glRotated(28.0, 1, 0, 0);
         Branch(len * 0.68, radius * 0.65);
         glPopMatrix();
      }
   }

   glPopMatrix();
}


void fractaltree(double x, double y, double z, double s)
{
   bound_table[n_bound++] = (Bound){.type=0, .wx=(float)x, .wy=(float)y, .r=(float)(0.1*s)};

   glPushMatrix();
   glTranslated(x, y, z);
   glScaled(s, s, s);

   Branch(1.0, 0.1);   // size of base branch

   glPopMatrix();
}


/* ── L-system plant ────────────────────────────────────────────── */

#define LS_BUFSIZE 65536   // hard ceiling that caps the size of the expanded string
static char   ls_src[LS_BUFSIZE];   // holds the expanded string
static char   ls_tmp[LS_BUFSIZE];
static double ls_rstack[512];


/*
 *  Draw an L-system plant at (x,y,z), overall scale s, initial th rotation around Z.
 *  axiom is expanded by replacing every 'F' with rule, then
 *  interpreted by a turtle that starts pointing up (+Z):
 *    F   draw a tapered branch forward and advance
 *    +   rotate left  by angle degrees (around local Y)
 *    -   rotate right by angle degrees (around local Y)
 *    <   tilt forward by angle degrees (around local X)
 *    >   tilt back    by angle degrees (around local X)
 *    [   push turtle state
 *    ]   pop turtle state
 *  segLen, angle, and radius are all tunable per call.
 */
void lsystem(double x, double y, double z, double s, double yaw,
             const char* axiom, const char* rule, int depth,
             double segLen, double angle, double radius)
{
   bound_table[n_bound++] = (Bound){.type=0, .wx=(float)x, .wy=(float)y, .r=(float)(radius*s)};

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

   int    rtop          = 0;
   double r             = radius;
   int    bracket_depth = 0;  /* current [ nesting level; equals expansion depth at leaf tips */

   for (const char* p = ls_src; *p; p++)
   {
      switch (*p)
      {
         case 'F':
         {
            {
               float t = (float)(r / radius);
               if (t > 1.0f) t = 1.0f;
               glColor3f(0.25f + 0.20f*t, 0.14f + 0.12f*t, 0.05f);
            }
            if (ntex)
            {
               glEnable(GL_TEXTURE_2D);
               glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
               glBindTexture(GL_TEXTURE_2D, texture[TEX_TRUNK]);
            }
            Segment(r, r * 0.80, segLen);
            if (ntex) glDisable(GL_TEXTURE_2D);
            glTranslated(0, 0, segLen);
            r *= 0.80;
            /* Leaf cluster: last F inside any bracket (genuine branch tip) */
            if (*(p+1) == ']' && bracket_depth > 0)
            {
               glColor3f(0.15f, 0.58f, 0.10f);
               if (ntex)
               {
                  glEnable(GL_TEXTURE_2D);
                  glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
                  glBindTexture(GL_TEXTURE_2D, texture[TEX_LEAF]);
               }
               Icosahedron(segLen * 0.3);
               if (ntex) glDisable(GL_TEXTURE_2D);
            }
            break;
         }
         case '+': glRotated(+angle, 0, 1, 0); break;
         case '-': glRotated(-angle, 0, 1, 0); break;
         case '<': glRotated(+angle, 1, 0, 0); break;
         case '>': glRotated(-angle, 1, 0, 0); break;
         case '[':
            glPushMatrix();
            ls_rstack[rtop++] = r;
            bracket_depth++;
            break;
         case ']':
            glPopMatrix();
            if (rtop > 0) r = ls_rstack[--rtop];
            bracket_depth--;
            break;
      }
   }

   glPopMatrix();
}
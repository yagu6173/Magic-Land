/*
 * Final Project
 *
 *
 * Key bindings:
 * o/O    Cycle through objects (all/land/plane/houses/trees)
 * t/T    Toggle textures on/off
 * m/M    Toggle between orthogonal, perspective and first-person views
 * +/-    Changes field of view for perspective
 * a/A    Toggle axes
 * l     Toggle lighting on/off
 * L     Toggle smooth/flat shading
 * i/I    Decrease/increase ambient light
 * d/D    Decrease/increase diffuse light
 * s/S    Decrease/increase specular light
 * e/E    Decrease/increase emitted light
 * n/N    Decrease/increase shininess
 * [/]    Lower/raise light elevation
 * arrows  Change view angle of azimuth and elevation (or drive car in car-control mode)
 * c/C    Toggle car-control mode (arrows drive the car instead of rotating view)
 * k/K    Toggle skybox on/off
 * v/V    Toggle day / night lighting
 * f/F    Move forward in first-person view
 * b/B    Move backward in first-person view
 * PgDn/PgUp Zoom in and out
 * 0     Reset all view angles
 * ESC    Exit
 */

#include "objects.h"

// Projection parameters
int axes=1;   // Display axes
int mode=0;   // Projection mode
int th=0;    // Azimuth of view angle rotating around (0,0,1)
int ph=0;    // Elevation of view angle rotating around (1,0,0)
int step=0;   // Step counter for first person movement
int t = 0;    // Step direction for first person movement
int alpha=0;   // First person view horizontal angle
int beta=0;   // First person view vertical angle
int fov=55;   // Field of view (for perspective)
double asp=1;  // Aspect ratio
double dim=5.0; // Size of world
const char* text[] = {"Orthogonal","Perspective","First Person"};
double FV_Ex = 0.0;
double FV_Ey = -3.0;
double FV_Ez = 1;

// Lighting parameters
int light  = 1; // Lighting enabled
int smooth  = 1; // Smooth/flat shading
int ambient = 60; // Ambient intensity (%)
int diffuse = 60; // Diffuse intensity (%)
int specular = 0; // Specular intensity (%)
int emission = 0; // Emission intensity (%)
int shininess = 0; // Shininess (power of two, -1..7)
float shiny = 1; // Shininess (actual GL value)
int zh    = 90; // Azimuth of orbiting light
float zlight = 3; // Elevation of light
int obj   = 0; // 0=all 1=land 2=airplane 3=houses 4=trees 5=car 6=street 7=bridge 8=boat 9=giraffe 10=bus 11=busstop 12=fractaltree 13=trafficlight

// Textures — indexed by TEX_* constants in objects.h
unsigned int texture[9];
int ntex = 1;

// Skybox
int sky_on = 1;
unsigned int sky[6]; /* 0=N 1=S 2=E 3=W 4=up 5=down */

// Day / night mode
int daylight = 1;   /* 1=day (orbiting sun), 0=night (lamp + headlights) */

// Car movement state
double carX = -2.0;
double carY = 2.0;
double carTh = 180.0;
int  carControl = 0; /* 0 = arrow keys move view, 1 = arrow keys drive car */

/*
 * Draw sky box of half-dimension D using 6 individual face textures.
 * hw3 is z-up: up=z+1, down=z-1, sides are xy-plane walls.
 *  sky[0]=N(-y) sky[1]=S(+y) sky[2]=E(+x) sky[3]=W(-x)
 *  sky[4]=up(+z) sky[5]=down(-z)
 */
static void Sky(double D)
{
   glPushMatrix();
   glScaled(D,D,D);
   glEnable(GL_TEXTURE_2D);
   if (daylight)
      glColor3f(1.0f, 1.0f, 1.0f);
   else
      glColor3f(0.15f, 0.15f, 0.22f); /* dark blue-grey for night */

   glBindTexture(GL_TEXTURE_2D,sky[0]); /* North: y=-1 */
   glBegin(GL_QUADS);
   glTexCoord2f(0,0); glVertex3f(-1,-1,-1);
   glTexCoord2f(1,0); glVertex3f(+1,-1,-1);
   glTexCoord2f(1,1); glVertex3f(+1,-1,+1);
   glTexCoord2f(0,1); glVertex3f(-1,-1,+1);
   glEnd();

   glBindTexture(GL_TEXTURE_2D,sky[1]); /* South: y=+1 */
   glBegin(GL_QUADS);
   glTexCoord2f(0,0); glVertex3f(+1,+1,-1);
   glTexCoord2f(1,0); glVertex3f(-1,+1,-1);
   glTexCoord2f(1,1); glVertex3f(-1,+1,+1);
   glTexCoord2f(0,1); glVertex3f(+1,+1,+1);
   glEnd();

   glBindTexture(GL_TEXTURE_2D,sky[2]); /* East: x=+1 */
   glBegin(GL_QUADS);
   glTexCoord2f(0,0); glVertex3f(+1,-1,-1);
   glTexCoord2f(1,0); glVertex3f(+1,+1,-1);
   glTexCoord2f(1,1); glVertex3f(+1,+1,+1);
   glTexCoord2f(0,1); glVertex3f(+1,-1,+1);
   glEnd();

   glBindTexture(GL_TEXTURE_2D,sky[3]); /* West: x=-1 */
   glBegin(GL_QUADS);
   glTexCoord2f(0,0); glVertex3f(-1,+1,-1);
   glTexCoord2f(1,0); glVertex3f(-1,-1,-1);
   glTexCoord2f(1,1); glVertex3f(-1,-1,+1);
   glTexCoord2f(0,1); glVertex3f(-1,+1,+1);
   glEnd();

   glBindTexture(GL_TEXTURE_2D,sky[4]); /* Up: z=+1 */
   glBegin(GL_QUADS);
   glTexCoord2f(0,0); glVertex3f(-1,-1,+1);
   glTexCoord2f(1,0); glVertex3f(+1,-1,+1);
   glTexCoord2f(1,1); glVertex3f(+1,+1,+1);
   glTexCoord2f(0,1); glVertex3f(-1,+1,+1);
   glEnd();

   glBindTexture(GL_TEXTURE_2D,sky[5]); /* Down: z=-1 */
   glBegin(GL_QUADS);
   glTexCoord2f(0,0); glVertex3f(-1,+1,-1);
   glTexCoord2f(1,0); glVertex3f(+1,+1,-1);
   glTexCoord2f(1,1); glVertex3f(+1,-1,-1);
   glTexCoord2f(0,1); glVertex3f(-1,-1,-1);
   glEnd();

   glDisable(GL_TEXTURE_2D);
   glPopMatrix();
}

/*
 * Circle-vs-AABB overlap test.
 * Returns 1 if a circle of radius r centred at (cx,cy) overlaps the box
 * [x0,x1] x [y0,y1] (in world xy).
 */
static int hitBox(double cx, double cy, double r,
                  double x0, double x1, double y0, double y1)
{
   double px = cx < x0 ? x0 : (cx > x1 ? x1 : cx);
   double py = cy < y0 ? y0 : (cy > y1 ? y1 : cy);
   double dx = cx - px, dy = cy - py;
   return (dx*dx + dy*dy) < (r*r);
}

/*
 * Returns 1 if the car's bounding disc (radius 0.40) centred at (cx,cy)
 * overlaps either house's footprint.
 *
 * House 1: house(2, 1.5, 0, 0.5,0.5,0.5, 0) → x∈[1.5,2.5] y∈[1.0,2.0]
 * House 2: house(-2,-1, 0, 0.3,0.2,0.5,90) → x∈[-2.2,-1.8] y∈[-1.3,-0.7]
 * (House 2 is rotated 90° so its local dx/dy axes swap in world space.)
 */
static int carCollide(double cx, double cy)
{
   const double R = 0.40;
   if (hitBox(cx, cy, R, 1.5, 2.5, 1.0, 2.0)) return 1;
   if (hitBox(cx, cy, R, -2.2, -1.8, -1.3, -0.7)) return 1;
   return 0;
}

/*
 * Set projection
 */
static void Project()
{
   glMatrixMode(GL_PROJECTION);
   glLoadIdentity();
   if (mode == 0)
      glOrtho(-asp*dim,+asp*dim, -dim,+dim, -dim,+dim);
   else
      gluPerspective(fov,asp,dim/4,4*dim);
   glMatrixMode(GL_MODELVIEW);
   glLoadIdentity();
}

/*
 * OpenGL (GLUT) calls this routine to display the scene
 */
void display()
{
   glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);
   glEnable(GL_DEPTH_TEST);
   glLoadIdentity();

   if (mode==0)
   {
      glRotatef(ph,1,0,0);
      glRotatef(th,0,0,1);
   }
   else if (mode==1)
   {
      double Ex = 2*dim*Sin(ph)*Sin(th);
      double Ey = 2*dim*Sin(ph)*Cos(th);
      double Ez = 2*dim*Cos(ph);
      double Ux = Cos(ph)*Sin(th);
      double Uy = Cos(ph)*Cos(th);
      double Uz = -Sin(ph);
      gluLookAt(Ex,Ey,Ez, 0,0,0, Ux,Uy,Uz);
   }
   else if (mode==2)
   {
      if (step!=0 && t!=0)
      {
         FV_Ex += t*Sin(alpha)*0.1;
         FV_Ey += t*Cos(alpha)*0.1;
         t = 0;
      }
      gluLookAt(FV_Ex,FV_Ey,FV_Ez,
                FV_Ex+Sin(alpha), FV_Ey+Cos(alpha), FV_Ez+Sin(beta),
                0, 0, 1);
   }

   // Draw skybox: rotation-only view so it follows the eye; no depth writes
   // so all scene geometry always passes the depth test and appears on top.
   if (sky_on)
   {
      glDisable(GL_LIGHTING);
      glDepthMask(GL_FALSE);
      GLfloat mv[16];
      glGetFloatv(GL_MODELVIEW_MATRIX, mv);
      mv[12] = mv[13] = mv[14] = 0;
      glPushMatrix();
      glLoadMatrixf(mv);
      Sky(dim);
      glPopMatrix();
      glDepthMask(GL_TRUE);
   }

   glShadeModel(smooth ? GL_SMOOTH : GL_FLAT);

   if (light)
   {
      glEnable(GL_NORMALIZE);
      glEnable(GL_LIGHTING);
      glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);
      glEnable(GL_COLOR_MATERIAL);

      if (daylight)
      {
         // --- Daylight: single orbiting sun (LIGHT0) ---
         float Ambient[] = {0.01f*ambient, 0.01f*ambient, 0.01f*ambient, 1.0f};
         float Diffuse[] = {0.01f*diffuse, 0.01f*diffuse, 0.01f*diffuse, 1.0f};
         float Specular[] = {0.01f*specular, 0.01f*specular, 0.01f*specular, 1.0f};
         float Position[] = {5*Cos(zh), 5*Sin(zh), zlight, 1.0f};
         float GlobAmb[] = {0.2f, 0.2f, 0.2f, 1.0f};
         glLightModelfv(GL_LIGHT_MODEL_AMBIENT, GlobAmb);
         glEnable(GL_LIGHT0);
         glLightfv(GL_LIGHT0, GL_AMBIENT, Ambient);
         glLightfv(GL_LIGHT0, GL_DIFFUSE, Diffuse);
         glLightfv(GL_LIGHT0, GL_SPECULAR, Specular);
         glLightfv(GL_LIGHT0, GL_POSITION, Position);
         glDisable(GL_LIGHT1); glDisable(GL_LIGHT2); glDisable(GL_LIGHT3);
         // Marker ball
         glDisable(GL_LIGHTING);
         glColor3f(1,1,0);
         glPushMatrix();
         glTranslatef(Position[0],Position[1],Position[2]);
         glutSolidSphere(0.1, 8, 8);
         glPopMatrix();
         glEnable(GL_LIGHTING);
      }
      else
      {
         // --- Nightlight: streetlamp (LIGHT1) + car headlights (LIGHT2/3) ---
         // Nearly-dark blue-grey global ambient
         float GlobAmb[] = {0.03f, 0.03f, 0.06f, 1.0f};
         glLightModelfv(GL_LIGHT_MODEL_AMBIENT, GlobAmb);
         glDisable(GL_LIGHT0);

         // Streetlamp at world (0.5, 1.2, ~1.5) — warm yellow point light
         float LampPos[] = {0.50f, 1.20f, 1.50f, 1.0f};
         float LampAmb[] = {0.05f, 0.04f, 0.01f, 1.0f};
         float LampDiff[] = {0.90f, 0.80f, 0.40f, 1.0f};
         float LampSpec[] = {0.60f, 0.50f, 0.20f, 1.0f};
         glEnable(GL_LIGHT1);
         glLightfv(GL_LIGHT1, GL_AMBIENT, LampAmb);
         glLightfv(GL_LIGHT1, GL_DIFFUSE, LampDiff);
         glLightfv(GL_LIGHT1, GL_SPECULAR, LampSpec);
         glLightfv(GL_LIGHT1, GL_POSITION, LampPos);
         glLightf (GL_LIGHT1, GL_CONSTANT_ATTENUATION, 0.5f);
         glLightf (GL_LIGHT1, GL_LINEAR_ATTENUATION,  0.4f);
         glLightf (GL_LIGHT1, GL_QUADRATIC_ATTENUATION, 0.05f);

         // Car headlights — spotlights tracking the car's current position and heading.
         // Local headlight centres (±0.17, +0.9, 0.32) scaled by 0.5 = (±0.085, 0.45, 0.16).
         // Rotated by carTh around z then translated by (carX, carY, 0).
         double cosA = Cos(carTh), sinA = Sin(carTh);
         float HLAmb[] = {0.01f, 0.01f, 0.01f, 1.0f};
         float HLDiff[] = {0.95f, 0.95f, 0.85f, 1.0f};
         float HLSpec[] = {1.00f, 1.00f, 0.90f, 1.0f};
         /* Forward direction of car in world space */
         float HLDir[] = {(float)(-sinA), (float)cosA, -0.15f};

         float HL2Pos[] = {
            (float)(carX + 0.085*cosA - 0.45*sinA), /* right headlight x */
            (float)(carY + 0.085*sinA + 0.45*cosA), /* right headlight y */
            0.16f, 1.0f };
         glEnable(GL_LIGHT2);
         glLightfv(GL_LIGHT2, GL_AMBIENT,    HLAmb);
         glLightfv(GL_LIGHT2, GL_DIFFUSE,    HLDiff);
         glLightfv(GL_LIGHT2, GL_SPECULAR,   HLSpec);
         glLightfv(GL_LIGHT2, GL_POSITION,   HL2Pos);
         glLightfv(GL_LIGHT2, GL_SPOT_DIRECTION, HLDir);
         glLightf (GL_LIGHT2, GL_SPOT_CUTOFF,  45.0f);
         glLightf (GL_LIGHT2, GL_SPOT_EXPONENT, 2.0f);

         float HL3Pos[] = {
            (float)(carX - 0.085*cosA - 0.45*sinA), /* left headlight x */
            (float)(carY - 0.085*sinA + 0.45*cosA), /* left headlight y */
            0.16f, 1.0f };
         glEnable(GL_LIGHT3);
         glLightfv(GL_LIGHT3, GL_AMBIENT,    HLAmb);
         glLightfv(GL_LIGHT3, GL_DIFFUSE,    HLDiff);
         glLightfv(GL_LIGHT3, GL_SPECULAR,   HLSpec);
         glLightfv(GL_LIGHT3, GL_POSITION,   HL3Pos);
         glLightfv(GL_LIGHT3, GL_SPOT_DIRECTION, HLDir);
         glLightf (GL_LIGHT3, GL_SPOT_CUTOFF,  45.0f);
         glLightf (GL_LIGHT3, GL_SPOT_EXPONENT, 2.0f);
      }
   }
   else
      glDisable(GL_LIGHTING);

   if (obj==0 || obj==1) land(3,3,3);
   if (obj==0 || obj==2) SolidPlane(1,-0.5,0.05, 0,1,0, 0,0,1, 1);
   if (obj==0 || obj==3)
   {
      house( 2, 1.5,0, 0.5,0.5,0.5, 0);
      house(-2,-1,0, 0.3,0.2,0.5, 90);
      fence(-2,-1,0, 0.35, 0.45);  /* ring around the small house */
   }
   if (obj==0 || obj==4)
   {
      tree(-2,-2,0, 0.5);
      tree( 1, 2,0, 0.4);
      tree( 1,-2,0, 0.8);
      tree(-1, 1,0, 0.2);
   }
   if (obj==0 || obj==5)
      car(carX, carY, 0, 0.5, carTh);
   if (obj==0 || obj==6)
   {
      streetlamp(0.5, 1.2, 0, 1.0); // right shoulder, upper road
      stopsign( 0.5, -1.8, 0, 1.0); // right shoulder, lower road
   }
   if (obj==0 || obj==7)
      bridge(0, 0, 0, 1.0);     // road/river crossing at origin
   if (obj==0 || obj==8)
      boat(1.5, 0, 0.01, 1.0);    // on the river, east of the bridge
   if (obj==0 || obj==9)
      giraffe(1.7, -2.0, 0, 0.5);  // next to the largest tree at (1,-2,0)
   if (obj==0 || obj==10)
      bus(0.05, 1.5, 0, 0.45);    // on the road at the bus stop
   if (obj==0 || obj==11)
      busstop(0.55, 1.5, 0, 0.80);  // right shoulder, aligned with bus
   if (obj==0 || obj==12)
      fractaltree(2.5, 2.5, 0, 0.55); // northeast corner of the land
   if (obj==0 || obj==13)
      trafficlight(0.5, -0.6, 0, 0.85); // right shoulder, south approach to bridge

   glDisable(GL_LIGHTING);

   // Axes
   glColor3f(1,1,1);
   if (axes)
   {
      const double len=4.5;
      glBegin(GL_LINES);
      glVertex3d(0,0,0); glVertex3d(len,0,0);
      glVertex3d(0,0,0); glVertex3d(0,len,0);
      glVertex3d(0,0,0); glVertex3d(0,0,len);
      glEnd();
      glRasterPos3d(len,0,0); Print("X");
      glRasterPos3d(0,len,0); Print("Y");
      glRasterPos3d(0,0,len); Print("Z");
   }

   // HUD
   glWindowPos2i(5,5);
   if (mode == 2)
      Print("Angle=%d,%d FOV(+/)=%d Projection(M)=%s Light(l)=%s Mode(v)=%s Car(c)=%s",
            alpha,ph,fov,text[mode],light?"On":"Off",daylight?"Day":"Night",carControl?"Drive":"View");
   else
      Print("Angle=%d,%d Dim=%.1f FOV=%d Projection(M)=%s Light(l)=%s Mode(v)=%s Car(c)=%s",
            th,ph,dim,fov,text[mode],light?"On":"Off",daylight?"Day":"Night",carControl?"Drive":"View");
   if (light && daylight)
   {
      glWindowPos2i(5,25);
      Print("Ambient(I)=%d Diffuse(D)=%d Specular(S)=%d Emission(E)=%d Shininess(N)=%.0f",
            ambient,diffuse,specular,emission,shiny);
   }

   ErrCheck("display");
   glFlush();
   glutSwapBuffers();
}

/*
 * GLUT idle — animate the orbiting light
 */
void idle()
{
   double t = glutGet(GLUT_ELAPSED_TIME)/2000.0;
   zh = fmod(90*t, 360.0);
   glutPostRedisplay();
}

/*
 * GLUT special key handler
 */
void special(int key,int x,int y)
{
   if (carControl)
   {
      /* Car control mode: arrows steer and drive the car */
      const double speed = 0.15;
      if   (key == GLUT_KEY_LEFT) carTh -= 5;
      else if (key == GLUT_KEY_RIGHT) carTh += 5;
      else if (key == GLUT_KEY_UP)
      {
         double nx = carX - speed * Sin(carTh);
         double ny = carY + speed * Cos(carTh);
         if (!carCollide(nx, ny)) { carX = nx; carY = ny; }
      }
      else if (key == GLUT_KEY_DOWN)
      {
         double nx = carX + speed * Sin(carTh);
         double ny = carY - speed * Cos(carTh);
         if (!carCollide(nx, ny)) { carX = nx; carY = ny; }
      }
      carTh = fmod(carTh + 360.0, 360.0);
   }
   else if (mode != 2)
   {
      if   (key == GLUT_KEY_RIGHT) th += 5;
      else if (key == GLUT_KEY_LEFT) th -= 5;
      else if (key == GLUT_KEY_UP)  ph += 5;
      else if (key == GLUT_KEY_DOWN) ph -= 5;
   }
   else
   {
      if   (key == GLUT_KEY_RIGHT) alpha += 5;
      else if (key == GLUT_KEY_LEFT) alpha -= 5;
      else if (key == GLUT_KEY_UP)  beta += 5;
      else if (key == GLUT_KEY_DOWN) beta -= 5;
   }
   if   (key == GLUT_KEY_PAGE_UP)      dim += 0.1;
   else if (key == GLUT_KEY_PAGE_DOWN && dim>1) dim -= 0.1;
   th  %= 360;
   ph  %= 360;
   alpha %= 360;
   Project();
   glutPostRedisplay();
}

/*
 * GLUT keyboard handler
 */
void key(unsigned char ch,int x,int y)
{
   if   (ch == 27)          exit(0);
   else if (ch == '0')
   {
      th = ph = step = 0;
      FV_Ex = 0; FV_Ey = -3.0; alpha = 0;
   }
   else if (ch == 'a' || ch == 'A')   axes = 1-axes;
   else if (ch == '-' && ch>1)     fov--;
   else if (ch == '+' && ch<179)    fov++;
   else if (ch == 'm' || ch == 'M')   mode = (mode+1)%3;
   else if (ch == 'f' || ch == 'F')   { t = +1; step = 1; }
   else if (ch == 'b' || ch == 'B')   { t = -1; step = 1; }
   else if (ch == 'o') obj = (obj+1)%14;
   else if (ch == 'O') obj = (obj+13)%14;
   else if (ch == 'c' || ch == 'C')   carControl = 1-carControl;
   else if (ch == 'k' || ch == 'K')   sky_on = 1-sky_on;
   else if (ch == 'v' || ch == 'V')   daylight = 1-daylight;
   else if (ch == 't' || ch == 'T')   ntex = 1-ntex;
   else if (ch == 'l') light = 1-light;
   else if (ch == 'L') smooth= 1-smooth;
   else if (ch == 'i' && ambient>0)   ambient -= 5;
   else if (ch == 'I' && ambient<100)  ambient += 5;
   else if (ch == 'd' && diffuse>0)   diffuse -= 5;
   else if (ch == 'D' && diffuse<100)  diffuse += 5;
   else if (ch == 's' && specular>0)  specular -= 5;
   else if (ch == 'S' && specular<100) specular += 5;
   else if (ch == 'e' && emission>0)  emission -= 5;
   else if (ch == 'E' && emission<100) emission += 5;
   else if (ch == 'n' && shininess>-1) shininess--;
   else if (ch == 'N' && shininess<7)  shininess++;
   else if (ch == '[') zlight -= 0.2;
   else if (ch == ']') zlight += 0.2;
   shiny = shininess<0 ? 0 : pow(2.0, shininess);
   Project();
   glutPostRedisplay();
}

/*
 * GLUT reshape handler
 */
void reshape(int width,int height)
{
   asp = (height>0) ? (double)width/height : 1;
   glViewport(0,0, width,height);
   Project();
}

/*
 * Entry point
 */
int main(int argc,char* argv[])
{
   glutInit(&argc,argv);
   glutInitDisplayMode(GLUT_RGB | GLUT_DEPTH | GLUT_DOUBLE);
   glutInitWindowSize(600,600);
   glutCreateWindow("Magic Land: Yan Gu");
#ifdef USEGLEW
   if (glewInit()!=GLEW_OK) Fatal("Error initializing GLEW\n");
#endif
   glutDisplayFunc(display);
   glutReshapeFunc(reshape);
   glutSpecialFunc(special);
   glutKeyboardFunc(key);
   glutIdleFunc(idle);

   // Load textures from the textures/ subfolder
   texture[TEX_TRUNK] = LoadTexBMP("textures/trunk.bmp");
   texture[TEX_PLANE] = LoadTexBMP("textures/plane.bmp");
   texture[TEX_WATER] = LoadTexBMP("textures/water.bmp");
   texture[TEX_BRICK] = LoadTexBMP("textures/brick.bmp");
   texture[TEX_WOOD] = LoadTexBMP("textures/wood.bmp");
   texture[TEX_GRASS] = LoadTexBMP("textures/grassland.bmp");
   texture[TEX_LEAF] = LoadTexBMP("textures/leaf.bmp");
   texture[TEX_ROAD] = LoadTexBMP("textures/road.bmp");
   texture[TEX_WINDOW] = LoadTexBMP("textures/window.bmp");
   for (int i=0; i<9; i++)
   {
      glBindTexture(GL_TEXTURE_2D, texture[i]);
      glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
      glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
   }
   // Skybox — 6 individual face textures (GL_CLAMP_TO_EDGE avoids seam artefacts)
   sky[0] = LoadTexBMP("clouds1/clouds1_north.bmp");
   sky[1] = LoadTexBMP("clouds1/clouds1_south.bmp");
   sky[2] = LoadTexBMP("clouds1/clouds1_east.bmp");
   sky[3] = LoadTexBMP("clouds1/clouds1_west.bmp");
   sky[4] = LoadTexBMP("clouds1/clouds1_up.bmp");
   sky[5] = LoadTexBMP("clouds1/clouds1_down.bmp");
   for (int i=0; i<6; i++)
   {
      glBindTexture(GL_TEXTURE_2D, sky[i]);
      glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
      glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
   }

   glutMainLoop();
   return 0;
}



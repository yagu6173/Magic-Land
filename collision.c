#include "objects.h"

// Return 1 if a disc overlaps a disc
static int Hit(double cx1, double cy1, double r1, double cx2, double cy2, double r2) {
   double dx = cx1 - cx2;
   double dy = cy1 - cy2;
   double dr = r1 + r2;
   return (dx*dx + dy*dy) < (dr*dr); 
}

// Returns 1 if a disc overlaps the box
// static int HitBox(double cx, double cy, double r,
//                   double x0, double x1, double y0, double y1)
// {
//    double px = cx < x0 ? x0 : (cx > x1 ? x1 : cx);
//    double py = cy < y0 ? y0 : (cy > y1 ? y1 : cy);
//    double dx = cx - px, dy = cy - py;
//    return (dx*dx + dy*dy) < (r*r);
// }


int carCollide(double cx, double cy)
{
    const float r_car = 0.40;
    for (int i = 0; i < n_disc; i++){
        if (Hit(cx, cy, r_car, disc_table[i].wx, disc_table[i].wy, disc_table[i].r))
            return 1;
    }
   return 0;
}


void drawBounds(void)
{
   glDisable(GL_LIGHTING);
   glDisable(GL_TEXTURE_2D);
   glColor3f(1, 1, 1);
   for (int i = 0; i < n_disc; i++)
   {
      glPushMatrix();
      glTranslatef(disc_table[i].wx, disc_table[i].wy, 0.01);
      glBegin(GL_LINE_LOOP);
      for (int deg = 0; deg < 360; deg += 10)
         glVertex2f(disc_table[i].r * Cos(deg), disc_table[i].r * Sin(deg));
      glEnd();
      glPopMatrix();
   }
}
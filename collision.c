#include "objects.h"
#include <math.h>
// (assisted by AI coding)
/* broad phase: disc vs disc */
static int Hit(double cx1, double cy1, double r1, double cx2, double cy2, double r2)
{
    double dx = cx1-cx2, dy = cy1-cy2, dr = r1+r2;
    return dx*dx + dy*dy < dr*dr;
}

/* transform local polygon vertices to world space */
static void worldVerts(const Bound *b, float wx[], float wy[])
{
    float c = Cos(b->th), s = Sin(b->th);
    for (int i = 0; i < b->n; i++)
    {
        wx[i] = b->wx + b->vx[i]*c - b->vy[i]*s;
        wy[i] = b->wy + b->vx[i]*s + b->vy[i]*c;
    }
}

/* project polygon onto axis, return interval [mn, mx] */
static void projectPoly(const float wx[], const float wy[], int n,
                        float ax, float ay, float *mn, float *mx)
{
    *mn = *mx = wx[0]*ax + wy[0]*ay;
    for (int i = 1; i < n; i++)
    {
        float d = wx[i]*ax + wy[i]*ay;
        if (d < *mn) *mn = d;
        if (d > *mx) *mx = d;
    }
}

/* largest vertex distance from local origin — broad-phase radius for polygons */
static float boundingR(const Bound *b)
{
    float best = 0;
    for (int i = 0; i < b->n; i++)
    {
        float d = b->vx[i]*b->vx[i] + b->vy[i]*b->vy[i];
        if (d > best) best = d;
    }
    return sqrtf(best);
}

/* build car as a polygon Bound at the proposed new position */
static Bound carBound(float cx, float cy)
{
    Bound b;
    b.type = 1;
    b.wx = cx; b.wy = cy; b.th = (float)carTh;
    b.r  = 0;  b.n  = 4;
    b.vx[0]=-0.12f; b.vy[0]=-0.45f;
    b.vx[1]= 0.12f; b.vy[1]=-0.45f;
    b.vx[2]= 0.12f; b.vy[2]= 0.45f;
    b.vx[3]=-0.12f; b.vy[3]= 0.45f;
    return b;
}

/* narrow: car polygon vs disc — Separating Axis Test
 * If any axis shows a gap between the two shapes' shadows (projection), no collision.
 * Axes to try: (1) each edge's outward normal, (2) disc center to the nearest corner. */
static int polyVsDisc(const Bound *poly, float cx, float cy, float r)
{
    float wx[8], wy[8];
    worldVerts(poly, wx, wy);

    /* axis 1: perpendicular to each edge — catches face collisions */
    for (int i = 0; i < poly->n; i++)
    {
        int j = (i+1) % poly->n;
        float ax = -(wy[j]-wy[i]);
        float ay =   wx[j]-wx[i];
        float len = sqrtf(ax*ax + ay*ay);
        if (len == 0) continue;
        ax /= len; ay /= len;

        float mn, mx;
        projectPoly(wx, wy, poly->n, ax, ay, &mn, &mx);
        float dc = cx*ax + cy*ay;               /* disc center projected */
        if (dc+r < mn || dc-r > mx) return 0;  /* gap → no collision */
    }

    /* axis 2: disc center → nearest vertex — catches corner collisions */
    float bestDist = 1e9f;
    int best = 0;
    for (int i = 0; i < poly->n; i++)
    {
        float dx = wx[i]-cx, dy = wy[i]-cy;
        float d = dx*dx + dy*dy;
        if (d < bestDist) { bestDist = d; best = i; }
    }
    float ax = wx[best]-cx, ay = wy[best]-cy;
    float len = sqrtf(ax*ax + ay*ay);
    if (len > 0)
    {
        ax /= len; ay /= len;
        float mn, mx;
        projectPoly(wx, wy, poly->n, ax, ay, &mn, &mx);
        float dc = cx*ax + cy*ay;
        if (dc+r < mn || dc-r > mx) return 0;  /* gap → no collision */
    }

    return 1;  /* all axes overlap → collision */
}

/* narrow: car polygon vs polygon obstacle */
static int polyVsPoly(const Bound *a, const Bound *b)
{
    float awx[8], awy[8], bwx[8], bwy[8];
    worldVerts(a, awx, awy);
    worldVerts(b, bwx, bwy);

    for (int pass = 0; pass < 2; pass++)
    {
        float *ex = pass ? bwx : awx;
        float *ey = pass ? bwy : awy;
        int    en = pass ? b->n : a->n;
        for (int i = 0; i < en; i++)
        {
            int j = (i+1) % en;
            float ax = -(ey[j]-ey[i]);
            float ay =   ex[j]-ex[i];
            float minA, maxA, minB, maxB;
            projectPoly(awx, awy, a->n, ax, ay, &minA, &maxA);
            projectPoly(bwx, bwy, b->n, ax, ay, &minB, &maxB);
            if (maxA < minB || maxB < minA) return 0;
        }
    }
    return 1;
}

/* dispatch narrow phase based on obstacle type */
static int HitNarrow(const Bound *car, const Bound *obs)
{
    if (obs->type == 0)
        return polyVsDisc(car, obs->wx, obs->wy, obs->r);
    else
        return polyVsPoly(car, obs);
}

int carCollide(double cx, double cy)
{
    const float r_car = 0.40f;
    Bound car = carBound(cx, cy);
    for (int i = 0; i < n_bound; i++)
    {
        Bound *b = &bound_table[i];
        float br = (b->type == 0) ? b->r : boundingR(b);
        if (!Hit(cx, cy, r_car, b->wx, b->wy, br)) continue;
        if (HitNarrow(&car, b)) return 1;
    }
    return 0;
}

void drawBounds(void)
{
    glDisable(GL_LIGHTING);
    glDisable(GL_TEXTURE_2D);
    glDisable(GL_DEPTH_TEST);

    for (int i = 0; i < n_bound; i++)
    {
        Bound *b = &bound_table[i];
        if (b->type == 0)
        {
            glColor3f(1, 0, 0);
            glPushMatrix();
            glTranslatef(b->wx, b->wy, 0.01f);
            glBegin(GL_LINE_LOOP);
            for (int deg = 0; deg < 360; deg += 10)
                glVertex2f(b->r*Cos(deg), b->r*Sin(deg));
            glEnd();
            glPopMatrix();
        }
        else
        {
            float wx[8], wy[8];
            worldVerts(b, wx, wy);
            glColor3f(0, 1, 0);
            glBegin(GL_LINE_LOOP);
            for (int j = 0; j < b->n; j++)
                glVertex3f(wx[j], wy[j], 0.01f);
            glEnd();
        }
    }

      Bound c = carBound(carX, carY);
      float wx[8], wy[8];
      worldVerts(&c, wx, wy);
      glColor3f(1, 1, 1);
      glBegin(GL_LINE_LOOP);
      for (int j = 0; j < c.n; j++)
            glVertex3f(wx[j], wy[j], 0.01f);
      glEnd();


    glEnable(GL_DEPTH_TEST);
}
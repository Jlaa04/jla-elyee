#include "ball.h"
#include <math.h>
#include <SDL.h>

const float GRAVITY = 900.0f;
const float BOUNCE = 0.65f;
const float AIR_DRAG = 0.999f;
const float GROUND_FRICTION = 0.985f;

void initBall(Ball *b) {
    b->x = 600;
    b->y = 300;
    b->vx = 0;
    b->vy = 0;
    b->r = 22;
}

void updateBall(Ball *b, float dt, int SCREEN_W, int SCREEN_H, int FLOOR_Y) {

    b->vy += GRAVITY * dt;

    b->x += b->vx * dt;
    b->y += b->vy * dt;

    // Sol
    if (b->y + b->r >= FLOOR_Y) {
        b->y = FLOOR_Y - b->r;
        b->vy = -b->vy * BOUNCE;
        b->vx *= GROUND_FRICTION;

        if (fabs(b->vy) < 20)
            b->vy = 0;
    }

    // Murs
    if (b->x - b->r < 0) {
        b->x = b->r;
        b->vx = fabs(b->vx) * 0.7f;
    }

    if (b->x + b->r > SCREEN_W) {
        b->x = SCREEN_W - b->r;
        b->vx = -fabs(b->vx) * 0.7f;
    }

    // Plafond
    if (b->y - b->r < 0) {
        b->y = b->r;
        b->vy = fabs(b->vy) * 0.7f;
    }

    // friction air
    b->vx *= AIR_DRAG;
    b->vy *= AIR_DRAG;
}


// ============================================================================
//           COLLISION JOUEUR ↔ BALLE (ANTI-COLLAGE + TIR AMÉLIORÉ)
// ============================================================================
void handleBallPlayerCollision(Ball *b, Player *p, int isShooting)
{
    float dx = b->x - p->x;
    float dy = b->y - p->y;
    float dist = sqrtf(dx*dx + dy*dy);
    float minDist = b->r + p->r;

    if (dist < minDist)
    {
        if (dist < 0.001f)
            dist = 0.001f;

        float nx = dx / dist;
        float ny = dy / dist;

        // -----------------------------------------------------
        // ANTI-COLLAGE : zone tampon
        // -----------------------------------------------------
        float safeDist = minDist + 4.0f;
        float push = safeDist - dist;

        b->x += nx * push;
        b->y += ny * push;

        // -----------------------------------------------------
        // ANTI-COLLAGE : vitesse minimale
        // -----------------------------------------------------
        float minSpeed = 120.0f;
        float speed = sqrtf(b->vx*b->vx + b->vy*b->vy);

        if (speed < minSpeed)
        {
            b->vx += nx * minSpeed;
            b->vy += ny * minSpeed;
        }

        // -----------------------------------------------------
        // TIR AMÉLIORÉ
        // -----------------------------------------------------
        if (isShooting)
        {
            float shootPower = 1500.0f;
            float upwardBoost = 180.0f;
            float hor = (b->x > p->x) ? 1.0f : -1.0f;

            // smash en saut
            if (!p->onGround)
                shootPower *= 1.35f;

            b->vx = hor * shootPower;
            b->vy = -fabs(upwardBoost);

            // spin léger
            b->vx += hor * 40.0f;

            return;  // important — pas de collision normale
        }

        // -----------------------------------------------------
        // REBOND NORMAL
        // -----------------------------------------------------
        float rvx = b->vx - p->vx;
        float rvy = b->vy - p->vy;
        float normalVel = rvx*nx + rvy*ny;

        float bounce = 0.85f;
        float impulse = -(1 + bounce) * normalVel;

        b->vx += impulse * nx;
        b->vy += impulse * ny;
    }
}


// ============================================================================
//                         BARRE TRANSVERSALE
// ============================================================================
void handleBallCrossbarCollision(Ball *b, int x, int y, int width, int height)
{
    int left   = x;
    int right  = x + width;
    int top    = y;
    int bottom = y + height;

    // hors zone horizontale -> pas collision
    if (b->x + b->r < left || b->x - b->r > right)
        return;

    // collision PAR DESSUS
    if (b->y + b->r > top && b->y < top)
    {
        b->y = top - b->r;
        b->vy = -fabs(b->vy) * 0.8f;
        b->vx *= 0.92f;
        return;
    }

    // collision PAR DESSOUS
    if (b->y - b->r < bottom && b->y > bottom)
    {
        b->y = bottom + b->r;
        b->vy = fabs(b->vy) * 0.8f;
        b->vx *= 0.92f;
        return;
    }

    // collision LATÉRALE
    if (b->y + b->r > top && b->y - b->r < bottom)
    {
        if (b->x < (left + right) / 2)
            b->x = left - b->r;
        else
            b->x = right + b->r;

        b->vx = -b->vx * 0.7f;
        b->vy *= 0.8f;
    }
}


// ============================================================================
//                         DESSIN DE LA BALLE
// ============================================================================
void drawBall(Ball *b, SDL_Renderer *renderer) {

    SDL_SetRenderDrawColor(renderer, 255, 255, 0, 255);

    for (int w = -b->r; w <= b->r; w++) {
        for (int h = -b->r; h <= b->r; h++) {
            if (w*w + h*h <= b->r*b->r)
                SDL_RenderDrawPoint(renderer, b->x + w, b->y + h);
        }
    }
}

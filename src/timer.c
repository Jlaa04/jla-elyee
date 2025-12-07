//
// Created by abirj on 03/12/2025.
//
#include "timer.h"

void initTimer(Timer *t) {
    t->start = SDL_GetPerformanceCounter();
    t->paused = 0;
    t->isPaused = 0;
    t->matchTime = 0;
}

void pauseTimer(Timer *t) {
    if (!t->isPaused) {
        t->paused = SDL_GetPerformanceCounter();
        t->isPaused = 1;
    }
}

void resumeTimer(Timer *t) {
    if (t->isPaused) {
        Uint64 now = SDL_GetPerformanceCounter();
        t->start += (now - t->paused);
        t->isPaused = 0;
    }
}

void resetTimer(Timer *t) {
    t->start = SDL_GetPerformanceCounter();
    t->matchTime = 0;
}

void updateTimer(Timer *t) {
    if (!t->isPaused) {
        Uint64 now = SDL_GetPerformanceCounter();
        float dt = (float)(now - t->start) / SDL_GetPerformanceFrequency();
        t->matchTime = dt;
    }
}

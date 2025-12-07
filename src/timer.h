//
// Created by abirj on 03/12/2025.
//
#ifndef TIMER_H
#define TIMER_H

#include <SDL.h>

typedef struct {
    Uint64 start;
    Uint64 paused;
    int isPaused;
    float matchTime;   // secondes écoulées
} Timer;

void initTimer(Timer* t);
void updateTimer(Timer* t);
void pauseTimer(Timer* t);
void resumeTimer(Timer* t);
void resetTimer(Timer* t);

#endif

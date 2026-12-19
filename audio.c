#include "game.h"
#include <math.h>

static Sound CreateLaserSound(float startFreq, float endFreq, float duration) {
    int sampleRate = 44100;
    int frameCount = (int)(sampleRate * duration);
    short *data = (short *)MemAlloc(frameCount * sizeof(short));
    float phase = 0.0f;

    for (int i = 0; i < frameCount; i++) {
        float t = (float)i / frameCount;
        float freq = startFreq + (endFreq - startFreq) * t;
        phase += (2.0f * PI * freq) / sampleRate;
        float env = 1.0f - t;
        float wave = (sinf(phase) > 0.0f) ? 1.0f : -1.0f;
        data[i] = (short)(wave * env * 6500.0f);
    }

    Wave w = { .frameCount = frameCount, .sampleRate = sampleRate, .sampleSize = 16, .channels = 1, .data = data };
    Sound s = LoadSoundFromWave(w);
    UnloadWave(w);
    return s;
}

static Sound CreateExplosionSound(void) {
    int sampleRate = 44100;
    int frameCount = (int)(sampleRate * 0.35f);
    short *data = (short *)MemAlloc(frameCount * sizeof(short));
    float lastSample = 0.0f;

    for (int i = 0; i < frameCount; i++) {
        float t = (float)i / frameCount;
        float white = ((float)GetRandomValue(-1000, 1000)) / 1000.0f;
        lastSample = (lastSample * 0.85f) + (white * 0.15f);
        float env = powf(1.0f - t, 1.5f);
        data[i] = (short)(lastSample * env * 22000.0f);
    }

    Wave w = { .frameCount = frameCount, .sampleRate = sampleRate, .sampleSize = 16, .channels = 1, .data = data };
    Sound s = LoadSoundFromWave(w);
    UnloadWave(w);
    return s;
}

static Sound CreatePowerupSound(void) {
    int sampleRate = 44100;
    int frameCount = (int)(sampleRate * 0.28f);
    short *data = (short *)MemAlloc(frameCount * sizeof(short));
    float phase = 0.0f;
    float notes[3] = { 523.25f, 659.25f, 783.99f }; // C5 -> E5 -> G5 arpeggio

    for (int i = 0; i < frameCount; i++) {
        float t = (float)i / frameCount;
        int noteIdx = (int)(t * 3.0f);
        if (noteIdx > 2) noteIdx = 2;
        phase += (2.0f * PI * notes[noteIdx]) / sampleRate;
        float env = 1.0f - (t * 0.5f);
        data[i] = (short)(sinf(phase) * env * 9000.0f);
    }

    Wave w = { .frameCount = frameCount, .sampleRate = sampleRate, .sampleSize = 16, .channels = 1, .data = data };
    Sound s = LoadSoundFromWave(w);
    UnloadWave(w);
    return s;
}

static Sound CreateWarpSound(void) {
    int sampleRate = 44100;
    int frameCount = (int)(sampleRate * 0.25f);
    short *data = (short *)MemAlloc(frameCount * sizeof(short));
    float phase = 0.0f;

    for (int i = 0; i < frameCount; i++) {
        float t = (float)i / frameCount;
        float freq = 220.0f + sinf(t * 25.0f) * 140.0f + (t * 450.0f);
        phase += (2.0f * PI * freq) / sampleRate;
        float env = sinf(t * PI);
        data[i] = (short)(sinf(phase) * env * 9500.0f);
    }

    Wave w = { .frameCount = frameCount, .sampleRate = sampleRate, .sampleSize = 16, .channels = 1, .data = data };
    Sound s = LoadSoundFromWave(w);
    UnloadWave(w);
    return s;
}

GameAudio InitGameAudio(void) {
    GameAudio audio;
    audio.laser = CreateLaserSound(950.0f, 200.0f, 0.14f);
    audio.enemyLaser = CreateLaserSound(480.0f, 160.0f, 0.18f);
    audio.explosion = CreateExplosionSound();
    audio.powerup = CreatePowerupSound();
    audio.warp = CreateWarpSound();
    return audio;
}

void UnloadGameAudio(GameAudio audio) {
    UnloadSound(audio.laser);
    UnloadSound(audio.enemyLaser);
    UnloadSound(audio.explosion);
    UnloadSound(audio.powerup);
    UnloadSound(audio.warp);
}

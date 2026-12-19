#ifndef GAME_H
#define GAME_H

#include "raylib.h"
#include "raymath.h"

#define SCREEN_WIDTH 800
#define SCREEN_HEIGHT 600
#define MAX_BULLETS 40
#define MAX_ASTEROIDS 64
#define MAX_PARTICLES 200
#define MAX_POWERUPS 5
#define ASTEROID_VERTS 10

typedef enum GameScreen
{
    SCREEN_TITLE = 0,
    SCREEN_PLAYING,
    SCREEN_PAUSED,
    SCREEN_GAMEOVER
} GameScreen;

typedef enum PowerUpType
{
    POWERUP_RAPID_FIRE = 0,
    POWERUP_SHIELD = 1
} PowerUpType;

typedef struct Player
{
    Vector2 position;
    Vector2 velocity;
    float rotation;
    float radius;
    int lives;
    float invulnTimer;
    float fireCooldown;
    float rapidFireTimer;
    float hyperspaceCooldown;
    bool hasShield;
    bool thrusting;
} Player;

typedef struct Bullet
{
    Vector2 position;
    Vector2 velocity;
    float lifeTimer;
    float radius;
    bool fromEnemy;
    bool active;
} Bullet;

typedef struct Asteroid
{
    Vector2 position;
    Vector2 velocity;
    float rotation;
    float rotSpeed;
    float radius;
    int sizeTier; // 3 = Large, 2 = Medium, 1 = Small
    float offsets[ASTEROID_VERTS];
    bool active;
} Asteroid;

typedef struct UFO
{
    Vector2 position;
    Vector2 velocity;
    float radius;
    float fireTimer;
    float dirChangeTimer;
    bool isSmall; // Small UFOs are faster and aim accurately
    bool active;
} UFO;

typedef struct PowerUp
{
    Vector2 position;
    Vector2 velocity;
    float lifeTimer;
    float radius;
    PowerUpType type;
    bool active;
} PowerUp;

typedef struct Particle
{
    Vector2 position;
    Vector2 velocity;
    float life;
    float maxLife;
    Color color;
    bool active;
} Particle;

typedef struct GameAudio
{
    Sound laser;
    Sound enemyLaser;
    Sound explosion;
    Sound powerup;
    Sound warp;
} GameAudio;

// audio.c functions
GameAudio InitGameAudio(void);
void UnloadGameAudio(GameAudio audio);

#endif

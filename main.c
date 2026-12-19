#include "game.h"
#include <math.h>
#include <stdio.h>

int LoadHighScore(void)
{
    FILE *file = fopen("highscore.dat", "r");
    if (!file)
        return 0;

    int savedScore = 0;
    if (fscanf(file, "%d", &savedScore) != 1)
    {
        savedScore = 0;
    }
    fclose(file);
    return savedScore;
}

void SaveHighScore(int newHighScore)
{
    FILE *file = fopen("highscore.dat", "w");
    if (!file)
        return;

    fprintf(file, "%d\n", newHighScore);
    fclose(file);
}

Vector2 WrapPosition(Vector2 pos)
{
    if (pos.x < 0)
        pos.x += SCREEN_WIDTH;
    if (pos.x > SCREEN_WIDTH)
        pos.x -= SCREEN_WIDTH;
    if (pos.y < 0)
        pos.y += SCREEN_HEIGHT;
    if (pos.y > SCREEN_HEIGHT)
        pos.y -= SCREEN_HEIGHT;
    return pos;
}

void SpawnBullet(Bullet bullets[], Vector2 pos, Vector2 vel, float life, bool fromEnemy)
{
    for (int i = 0; i < MAX_BULLETS; i++)
    {
        if (!bullets[i].active)
        {
            bullets[i].position = pos;
            bullets[i].velocity = vel;
            bullets[i].lifeTimer = life;
            bullets[i].radius = fromEnemy ? 3.5f : 2.5f;
            bullets[i].fromEnemy = fromEnemy;
            bullets[i].active = true;
            return;
        }
    }
}

void SpawnAsteroid(Asteroid asteroids[], Vector2 pos, Vector2 vel, int sizeTier)
{
    for (int i = 0; i < MAX_ASTEROIDS; i++)
    {
        if (!asteroids[i].active)
        {
            asteroids[i].position = pos;
            asteroids[i].velocity = vel;
            asteroids[i].rotation = (float)GetRandomValue(0, 360);
            asteroids[i].rotSpeed = (float)GetRandomValue(-90, 90);
            asteroids[i].sizeTier = sizeTier;
            asteroids[i].radius = sizeTier * 16.0f;
            for (int v = 0; v < ASTEROID_VERTS; v++)
            {
                asteroids[i].offsets[v] = GetRandomValue(75, 115) / 100.0f;
            }
            asteroids[i].active = true;
            return;
        }
    }
}

void SpawnExplosion(Particle particles[], Vector2 pos, int count, Color color)
{
    int spawned = 0;
    for (int i = 0; i < MAX_PARTICLES && spawned < count; i++)
    {
        if (!particles[i].active)
        {
            float angle = GetRandomValue(0, 360) * DEG2RAD;
            float speed = (float)GetRandomValue(40, 230);
            particles[i].position = pos;
            particles[i].velocity = (Vector2){cosf(angle) * speed, sinf(angle) * speed};
            particles[i].maxLife = GetRandomValue(30, 75) / 100.0f;
            particles[i].life = particles[i].maxLife;
            particles[i].color = color;
            particles[i].active = true;
            spawned++;
        }
    }
}

void TrySpawnPowerUp(PowerUp powerups[], Vector2 pos)
{
    if (GetRandomValue(1, 100) > 22)
        return;

    for (int i = 0; i < MAX_POWERUPS; i++)
    {
        if (!powerups[i].active)
        {
            float angle = GetRandomValue(0, 360) * DEG2RAD;
            powerups[i].position = pos;
            powerups[i].velocity = (Vector2){cosf(angle) * 35.0f, sinf(angle) * 35.0f};
            powerups[i].lifeTimer = 9.0f;
            powerups[i].radius = 12.0f;
            powerups[i].type = (GetRandomValue(0, 1) == 0) ? POWERUP_RAPID_FIRE : POWERUP_SHIELD;
            powerups[i].active = true;
            return;
        }
    }
}

void StartWave(Asteroid asteroids[], Vector2 safePos, int wave)
{
    int count = 3 + wave;
    if (count > 10)
        count = 10;

    for (int i = 0; i < count; i++)
    {
        Vector2 pos = {(float)GetRandomValue(0, SCREEN_WIDTH), (float)GetRandomValue(0, SCREEN_HEIGHT)};
        while (Vector2Distance(pos, safePos) < 170.0f)
        {
            pos = (Vector2){(float)GetRandomValue(0, SCREEN_WIDTH), (float)GetRandomValue(0, SCREEN_HEIGHT)};
        }
        float angle = GetRandomValue(0, 360) * DEG2RAD;
        float speed = (float)GetRandomValue(55, 95 + (wave * 10));
        SpawnAsteroid(asteroids, pos, (Vector2){cosf(angle) * speed, sinf(angle) * speed}, 3);
    }
}

void SpawnUFO(UFO *ufo, int wave)
{
    bool spawnLeft = (GetRandomValue(0, 1) == 0);
    ufo->isSmall = (wave >= 2 && GetRandomValue(0, 1) == 1);
    ufo->radius = ufo->isSmall ? 12.0f : 20.0f;
    float speed = ufo->isSmall ? 165.0f : 110.0f;

    ufo->position = (Vector2){spawnLeft ? 0.0f : (float)SCREEN_WIDTH, (float)GetRandomValue(60, SCREEN_HEIGHT - 60)};
    ufo->velocity = (Vector2){spawnLeft ? speed : -speed, 0.0f};
    ufo->fireTimer = 1.2f;
    ufo->dirChangeTimer = 1.5f;
    ufo->active = true;
}

void ResetRun(Player *ship, Bullet bullets[], Asteroid asteroids[], PowerUp powerups[], Particle particles[], UFO *ufo, int *score, int *wave, float *ufoSpawnTimer)
{
    for (int i = 0; i < MAX_BULLETS; i++)
        bullets[i].active = false;
    for (int i = 0; i < MAX_ASTEROIDS; i++)
        asteroids[i].active = false;
    for (int i = 0; i < MAX_POWERUPS; i++)
        powerups[i].active = false;
    for (int i = 0; i < MAX_PARTICLES; i++)
        particles[i].active = false;
    ufo->active = false;
    *ufoSpawnTimer = 12.0f;

    ship->position = (Vector2){SCREEN_WIDTH / 2.0f, SCREEN_HEIGHT / 2.0f};
    ship->velocity = (Vector2){0.0f, 0.0f};
    ship->rotation = 0.0f;
    ship->radius = 12.0f;
    ship->lives = 3;
    ship->invulnTimer = 2.0f;
    ship->fireCooldown = 0.0f;
    ship->rapidFireTimer = 0.0f;
    ship->hyperspaceCooldown = 0.0f;
    ship->hasShield = false;
    ship->thrusting = false;

    *score = 0;
    *wave = 1;
    StartWave(asteroids, ship->position, *wave);
}

void DamagePlayer(Player *ship, Particle particles[], GameAudio audio, float *shakeTimer, float *shakeMag, GameScreen *screen, int score, int *highScore)
{
    if (ship->invulnTimer > 0.0f)
        return;

    if (ship->hasShield)
    {
        ship->hasShield = false;
        ship->invulnTimer = 1.2f;
        PlaySound(audio.explosion);
        SpawnExplosion(particles, ship->position, 25, SKYBLUE);
        *shakeTimer = 0.25f;
        *shakeMag = 6.0f;
        return;
    }

    PlaySound(audio.explosion);
    SpawnExplosion(particles, ship->position, 35, RED);
    *shakeTimer = 0.35f;
    *shakeMag = 8.0f;
    ship->lives--;

    if (ship->lives <= 0)
    {
        *screen = SCREEN_GAMEOVER;
        if (score > *highScore)
        {
            *highScore = score;
            SaveHighScore(*highScore);
        }
    }
    else
    {
        ship->position = (Vector2){SCREEN_WIDTH / 2.0f, SCREEN_HEIGHT / 2.0f};
        ship->velocity = (Vector2){0.0f, 0.0f};
        ship->rotation = 0.0f;
        ship->invulnTimer = 2.5f;
        ship->rapidFireTimer = 0.0f;
    }
}

void DrawAsteroids(Asteroid asteroids[], Vector2 cameraOffset)
{
    for (int i = 0; i < MAX_ASTEROIDS; i++)
    {
        if (!asteroids[i].active)
            continue;
        Vector2 center = Vector2Add(asteroids[i].position, cameraOffset);

        for (int v = 0; v < ASTEROID_VERTS; v++)
        {
            int nextV = (v + 1) % ASTEROID_VERTS;
            float a1 = (asteroids[i].rotation + (360.0f / ASTEROID_VERTS) * v) * DEG2RAD;
            float a2 = (asteroids[i].rotation + (360.0f / ASTEROID_VERTS) * nextV) * DEG2RAD;

            Vector2 p1 = {
                center.x + cosf(a1) * asteroids[i].radius * asteroids[i].offsets[v],
                center.y + sinf(a1) * asteroids[i].radius * asteroids[i].offsets[v]};
            Vector2 p2 = {
                center.x + cosf(a2) * asteroids[i].radius * asteroids[i].offsets[nextV],
                center.y + sinf(a2) * asteroids[i].radius * asteroids[i].offsets[nextV]};
            DrawLineV(p1, p2, LIGHTGRAY);
        }
    }
}

int main(void)
{
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Asteroids in C - Arcade Edition");
    InitAudioDevice();
    SetTargetFPS(60);

    GameAudio audio = InitGameAudio();

    Player ship = {0};
    Bullet bullets[MAX_BULLETS] = {0};
    Asteroid asteroids[MAX_ASTEROIDS] = {0};
    PowerUp powerups[MAX_POWERUPS] = {0};
    Particle particles[MAX_PARTICLES] = {0};
    UFO ufo = {0};

    GameScreen currentScreen = SCREEN_TITLE;
    int score = 0;
    int highScore = LoadHighScore();
    int wave = 1;
    float shakeTimer = 0.0f;
    float shakeMagnitude = 0.0f;
    float ufoSpawnTimer = 12.0f;

    // Spawn decorative background asteroids for the Title Screen
    StartWave(asteroids, (Vector2){-500.0f, -500.0f}, 3);

    const float ROTATION_SPEED = 250.0f;
    const float THRUST_ACCEL = 320.0f;
    const float FRICTION = 0.99f;
    const float BULLET_SPEED = 580.0f;

    while (!WindowShouldClose())
    {
        float dt = GetFrameTime();

        // Screen state transitions
        if (currentScreen == SCREEN_TITLE)
        {
            // Animate drifting asteroids behind the title menu
            for (int i = 0; i < MAX_ASTEROIDS; i++)
            {
                if (!asteroids[i].active)
                    continue;
                asteroids[i].position = WrapPosition(Vector2Add(asteroids[i].position, Vector2Scale(asteroids[i].velocity, dt)));
                asteroids[i].rotation += asteroids[i].rotSpeed * dt;
            }

            if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_SPACE))
            {
                ResetRun(&ship, bullets, asteroids, powerups, particles, &ufo, &score, &wave, &ufoSpawnTimer);
                currentScreen = SCREEN_PLAYING;
            }
        }
        else if (currentScreen == SCREEN_PLAYING)
        {
            if (IsKeyPressed(KEY_P))
            {
                currentScreen = SCREEN_PAUSED;
            }
            else
            {
                // Active Gameplay Update
                if (shakeTimer > 0.0f)
                    shakeTimer -= dt;

                for (int i = 0; i < MAX_PARTICLES; i++)
                {
                    if (!particles[i].active)
                        continue;
                    particles[i].position = Vector2Add(particles[i].position, Vector2Scale(particles[i].velocity, dt));
                    particles[i].life -= dt;
                    if (particles[i].life <= 0.0f)
                        particles[i].active = false;
                }

                if (ship.invulnTimer > 0.0f)
                    ship.invulnTimer -= dt;
                if (ship.fireCooldown > 0.0f)
                    ship.fireCooldown -= dt;
                if (ship.rapidFireTimer > 0.0f)
                    ship.rapidFireTimer -= dt;
                if (ship.hyperspaceCooldown > 0.0f)
                    ship.hyperspaceCooldown -= dt;

                // 1. Ship rotation & thrust
                if (IsKeyDown(KEY_LEFT) || IsKeyDown(KEY_A))
                    ship.rotation -= ROTATION_SPEED * dt;
                if (IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D))
                    ship.rotation += ROTATION_SPEED * dt;

                float rad = ship.rotation * DEG2RAD;
                Vector2 forward = {sinf(rad), -cosf(rad)};
                ship.thrusting = (IsKeyDown(KEY_UP) || IsKeyDown(KEY_W));

                if (ship.thrusting)
                {
                    ship.velocity = Vector2Add(ship.velocity, Vector2Scale(forward, THRUST_ACCEL * dt));
                    if (GetRandomValue(0, 1) == 0)
                    {
                        Vector2 tail = Vector2Add(ship.position, Vector2Rotate((Vector2){0, 14}, rad));
                        SpawnExplosion(particles, tail, 1, ORANGE);
                    }
                }

                // 2. Hyperspace Warp (Shift)
                if ((IsKeyPressed(KEY_LEFT_SHIFT) || IsKeyPressed(KEY_RIGHT_SHIFT)) && ship.hyperspaceCooldown <= 0.0f)
                {
                    PlaySound(audio.warp);
                    SpawnExplosion(particles, ship.position, 20, PURPLE);
                    ship.position = (Vector2){(float)GetRandomValue(60, SCREEN_WIDTH - 60), (float)GetRandomValue(60, SCREEN_HEIGHT - 60)};
                    ship.velocity = (Vector2){0.0f, 0.0f};
                    ship.invulnTimer = 0.6f;
                    ship.hyperspaceCooldown = 3.0f;
                    SpawnExplosion(particles, ship.position, 20, VIOLET);
                }

                ship.position = WrapPosition(Vector2Add(ship.position, Vector2Scale(ship.velocity, dt)));
                ship.velocity = Vector2Scale(ship.velocity, FRICTION);

                // 3. Fire laser
                bool wantsToShoot = (ship.rapidFireTimer > 0.0f) ? IsKeyDown(KEY_SPACE) : IsKeyPressed(KEY_SPACE);
                if (wantsToShoot && ship.fireCooldown <= 0.0f)
                {
                    Vector2 nose = Vector2Add(ship.position, Vector2Rotate((Vector2){0, -20}, rad));
                    Vector2 bVel = Vector2Add(ship.velocity, Vector2Scale(forward, BULLET_SPEED));
                    SpawnBullet(bullets, nose, bVel, 1.05f, false);
                    PlaySound(audio.laser);
                    ship.fireCooldown = (ship.rapidFireTimer > 0.0f) ? 0.09f : 0.16f;
                }

                // 4. Update PowerUps
                for (int i = 0; i < MAX_POWERUPS; i++)
                {
                    if (!powerups[i].active)
                        continue;
                    powerups[i].position = WrapPosition(Vector2Add(powerups[i].position, Vector2Scale(powerups[i].velocity, dt)));
                    powerups[i].lifeTimer -= dt;
                    if (powerups[i].lifeTimer <= 0.0f)
                    {
                        powerups[i].active = false;
                        continue;
                    }

                    if (CheckCollisionCircles(ship.position, ship.radius + 4.0f, powerups[i].position, powerups[i].radius))
                    {
                        powerups[i].active = false;
                        PlaySound(audio.powerup);
                        score += 100;
                        if (score > highScore)
                        {
                            highScore = score;
                            SaveHighScore(highScore);
                        }
                        if (powerups[i].type == POWERUP_RAPID_FIRE)
                        {
                            ship.rapidFireTimer = 8.0f;
                            SpawnExplosion(particles, ship.position, 15, GOLD);
                        }
                        else
                        {
                            ship.hasShield = true;
                            SpawnExplosion(particles, ship.position, 15, SKYBLUE);
                        }
                    }
                }

                // 5. Enemy UFO Logic
                if (!ufo.active)
                {
                    ufoSpawnTimer -= dt;
                    if (ufoSpawnTimer <= 0.0f)
                    {
                        SpawnUFO(&ufo, wave);
                        ufoSpawnTimer = (float)GetRandomValue(14, 22);
                    }
                }
                else
                {
                    ufo.position.x += ufo.velocity.x * dt;
                    ufo.position.y += ufo.velocity.y * dt;

                    if (ufo.position.y < 30.0f || ufo.position.y > SCREEN_HEIGHT - 30.0f)
                        ufo.velocity.y *= -1.0f;
                    if (ufo.position.x < -30.0f || ufo.position.x > SCREEN_WIDTH + 30.0f)
                        ufo.active = false;

                    ufo.dirChangeTimer -= dt;
                    if (ufo.dirChangeTimer <= 0.0f)
                    {
                        ufo.velocity.y = (float)GetRandomValue(-80, 80);
                        ufo.dirChangeTimer = (float)GetRandomValue(10, 22) / 10.0f;
                    }

                    ufo.fireTimer -= dt;
                    if (ufo.fireTimer <= 0.0f && ufo.active)
                    {
                        float aimAngle = ufo.isSmall
                                             ? atan2f(ship.position.y - ufo.position.y, ship.position.x - ufo.position.x)
                                             : GetRandomValue(0, 360) * DEG2RAD;
                        Vector2 ufoBulletVel = {cosf(aimAngle) * 340.0f, sinf(aimAngle) * 340.0f};
                        SpawnBullet(bullets, ufo.position, ufoBulletVel, 1.5f, true);
                        PlaySound(audio.enemyLaser);
                        ufo.fireTimer = ufo.isSmall ? 1.1f : 1.7f;
                    }

                    if (ufo.active && CheckCollisionCircles(ship.position, ship.radius, ufo.position, ufo.radius))
                    {
                        ufo.active = false;
                        DamagePlayer(&ship, particles, audio, &shakeTimer, &shakeMagnitude, &currentScreen, score, &highScore);
                    }
                }

                // 6. Update Bullets
                for (int i = 0; i < MAX_BULLETS; i++)
                {
                    if (!bullets[i].active)
                        continue;
                    bullets[i].position = WrapPosition(Vector2Add(bullets[i].position, Vector2Scale(bullets[i].velocity, dt)));
                    bullets[i].lifeTimer -= dt;
                    if (bullets[i].lifeTimer <= 0.0f)
                    {
                        bullets[i].active = false;
                        continue;
                    }

                    if (bullets[i].fromEnemy)
                    {
                        if (CheckCollisionCircles(bullets[i].position, bullets[i].radius, ship.position, ship.radius))
                        {
                            bullets[i].active = false;
                            DamagePlayer(&ship, particles, audio, &shakeTimer, &shakeMagnitude, &currentScreen, score, &highScore);
                        }
                    }
                    else if (ufo.active)
                    {
                        if (CheckCollisionCircles(bullets[i].position, bullets[i].radius, ufo.position, ufo.radius))
                        {
                            bullets[i].active = false;
                            ufo.active = false;
                            score += ufo.isSmall ? 500 : 200;
                            if (score > highScore)
                            {
                                highScore = score;
                                SaveHighScore(highScore);
                            }
                            PlaySound(audio.explosion);
                            SpawnExplosion(particles, ufo.position, 28, LIME);
                            shakeTimer = 0.25f;
                            shakeMagnitude = 6.0f;
                        }
                    }
                }

                // 7. Update Asteroids & Collisions
                int activeAsteroids = 0;
                for (int i = 0; i < MAX_ASTEROIDS; i++)
                {
                    if (!asteroids[i].active)
                        continue;
                    activeAsteroids++;

                    asteroids[i].position = WrapPosition(Vector2Add(asteroids[i].position, Vector2Scale(asteroids[i].velocity, dt)));
                    asteroids[i].rotation += asteroids[i].rotSpeed * dt;

                    if (CheckCollisionCircles(ship.position, ship.radius, asteroids[i].position, asteroids[i].radius * 0.85f))
                    {
                        DamagePlayer(&ship, particles, audio, &shakeTimer, &shakeMagnitude, &currentScreen, score, &highScore);
                    }

                    for (int b = 0; b < MAX_BULLETS; b++)
                    {
                        if (!bullets[b].active || bullets[b].fromEnemy)
                            continue;

                        if (CheckCollisionCircles(bullets[b].position, bullets[b].radius, asteroids[i].position, asteroids[i].radius))
                        {
                            bullets[b].active = false;
                            asteroids[i].active = false;
                            score += (4 - asteroids[i].sizeTier) * 25;
                            if (score > highScore)
                            {
                                highScore = score;
                                SaveHighScore(highScore);
                            }

                            PlaySound(audio.explosion);
                            SpawnExplosion(particles, asteroids[i].position, asteroids[i].sizeTier * 8, LIGHTGRAY);
                            TrySpawnPowerUp(powerups, asteroids[i].position);
                            shakeTimer = 0.12f;
                            shakeMagnitude = asteroids[i].sizeTier * 1.8f;

                            if (asteroids[i].sizeTier > 1)
                            {
                                int nextTier = asteroids[i].sizeTier - 1;
                                for (int s = 0; s < 2; s++)
                                {
                                    float splitAngle = GetRandomValue(0, 360) * DEG2RAD;
                                    float splitSpeed = (float)GetRandomValue(85, 160);
                                    Vector2 splitVel = {cosf(splitAngle) * splitSpeed, sinf(splitAngle) * splitSpeed};
                                    SpawnAsteroid(asteroids, asteroids[i].position, splitVel, nextTier);
                                }
                            }
                            break;
                        }
                    }
                }

                // 8. Wave Cleared
                if (activeAsteroids == 0 && !ufo.active)
                {
                    wave++;
                    ship.invulnTimer = 2.0f;
                    StartWave(asteroids, ship.position, wave);
                }
            }
        }
        else if (currentScreen == SCREEN_PAUSED)
        {
            if (IsKeyPressed(KEY_P))
            {
                currentScreen = SCREEN_PLAYING;
            }
            else if (IsKeyPressed(KEY_M))
            {
                // Return to Title Screen
                for (int i = 0; i < MAX_ASTEROIDS; i++)
                    asteroids[i].active = false;
                StartWave(asteroids, (Vector2){-500.0f, -500.0f}, 3);
                currentScreen = SCREEN_TITLE;
            }
        }
        else if (currentScreen == SCREEN_GAMEOVER)
        {
            // Keep particles fading out on Game Over
            for (int i = 0; i < MAX_PARTICLES; i++)
            {
                if (!particles[i].active)
                    continue;
                particles[i].position = Vector2Add(particles[i].position, Vector2Scale(particles[i].velocity, dt));
                particles[i].life -= dt;
                if (particles[i].life <= 0.0f)
                    particles[i].active = false;
            }

            if (IsKeyPressed(KEY_R))
            {
                ResetRun(&ship, bullets, asteroids, powerups, particles, &ufo, &score, &wave, &ufoSpawnTimer);
                currentScreen = SCREEN_PLAYING;
            }
            else if (IsKeyPressed(KEY_M))
            {
                for (int i = 0; i < MAX_ASTEROIDS; i++)
                    asteroids[i].active = false;
                StartWave(asteroids, (Vector2){-500.0f, -500.0f}, 3);
                currentScreen = SCREEN_TITLE;
            }
        }

        // --- RENDER ---
        Vector2 cameraOffset = {0.0f, 0.0f};
        if (currentScreen == SCREEN_PLAYING && shakeTimer > 0.0f)
        {
            cameraOffset.x = (float)GetRandomValue(-100, 100) / 100.0f * shakeMagnitude;
            cameraOffset.y = (float)GetRandomValue(-100, 100) / 100.0f * shakeMagnitude;
        }

        BeginDrawing();
        ClearBackground(BLACK);

        if (currentScreen == SCREEN_TITLE)
        {
            DrawAsteroids(asteroids, (Vector2){0.0f, 0.0f});

            const char *title = "ASTEROIDS";
            int titleW = MeasureText(title, 64);
            DrawText(title, SCREEN_WIDTH / 2 - titleW / 2, 110, 64, RAYWHITE);

            const char *bestText = TextFormat("HIGH SCORE: %d", highScore);
            int bestW = MeasureText(bestText, 22);
            DrawText(bestText, SCREEN_WIDTH / 2 - bestW / 2, 190, 22, GOLD);

            // Blinking arcade prompt
            if (((int)(GetTime() * 2.5) % 2) == 0)
            {
                const char *startText = "PRESS [ENTER] OR [SPACE] TO LAUNCH";
                int startW = MeasureText(startText, 22);
                DrawText(startText, SCREEN_WIDTH / 2 - startW / 2, 275, 22, SKYBLUE);
            }

            // Controls Legend Box
            DrawRectangleLines(SCREEN_WIDTH / 2 - 210, 345, 420, 175, DARKGRAY);
            DrawText("CONTROLS", SCREEN_WIDTH / 2 - MeasureText("CONTROLS", 18) / 2, 360, 18, LIGHTGRAY);
            DrawText("WASD / ARROWS  -  Rotate & Thrust", SCREEN_WIDTH / 2 - 165, 392, 16, GRAY);
            DrawText("SPACE          -  Fire Laser", SCREEN_WIDTH / 2 - 165, 418, 16, GRAY);
            DrawText("SHIFT          -  Hyperspace Warp", SCREEN_WIDTH / 2 - 165, 444, 16, GRAY);
            DrawText("P              -  Pause Game", SCREEN_WIDTH / 2 - 165, 470, 16, GRAY);
        }
        else
        {
            // Draw Gameplay World (Playing, Paused, or Game Over)
            for (int i = 0; i < MAX_PARTICLES; i++)
            {
                if (!particles[i].active)
                    continue;
                float alpha = particles[i].life / particles[i].maxLife;
                DrawCircleV(Vector2Add(particles[i].position, cameraOffset), 2.0f, Fade(particles[i].color, alpha));
            }

            for (int i = 0; i < MAX_POWERUPS; i++)
            {
                if (!powerups[i].active)
                    continue;
                Vector2 pPos = Vector2Add(powerups[i].position, cameraOffset);
                Color pColor = (powerups[i].type == POWERUP_RAPID_FIRE) ? GOLD : SKYBLUE;
                const char *label = (powerups[i].type == POWERUP_RAPID_FIRE) ? "R" : "S";
                DrawCircleLinesV(pPos, powerups[i].radius, pColor);
                DrawText(label, (int)pPos.x - 4, (int)pPos.y - 7, 15, pColor);
            }

            bool visible = (ship.invulnTimer <= 0.0f) || (((int)(ship.invulnTimer * 12.0f)) % 2 == 0);
            if (currentScreen != SCREEN_GAMEOVER && visible)
            {
                float rad = ship.rotation * DEG2RAD;
                Vector2 pos = Vector2Add(ship.position, cameraOffset);
                Vector2 nose = Vector2Add(pos, Vector2Rotate((Vector2){0, -20}, rad));
                Vector2 left = Vector2Add(pos, Vector2Rotate((Vector2){-12, 14}, rad));
                Vector2 right = Vector2Add(pos, Vector2Rotate((Vector2){12, 14}, rad));
                DrawTriangleLines(nose, left, right, (ship.rapidFireTimer > 0.0f) ? GOLD : RAYWHITE);

                if (ship.hasShield)
                {
                    DrawCircleLinesV(pos, 24.0f, SKYBLUE);
                }

                if (ship.thrusting && currentScreen == SCREEN_PLAYING && ((int)(GetTime() * 30.0) % 2 == 0))
                {
                    Vector2 fLeft = Vector2Add(pos, Vector2Rotate((Vector2){-6, 14}, rad));
                    Vector2 fRight = Vector2Add(pos, Vector2Rotate((Vector2){6, 14}, rad));
                    Vector2 fTip = Vector2Add(pos, Vector2Rotate((Vector2){0, 26}, rad));
                    DrawTriangleLines(fLeft, fTip, fRight, ORANGE);
                }
            }

            if (ufo.active)
            {
                Vector2 uPos = Vector2Add(ufo.position, cameraOffset);
                float r = ufo.radius;
                DrawEllipseLines((int)uPos.x, (int)uPos.y, r, r * 0.45f, LIME);
                DrawLineV((Vector2){uPos.x - r * 0.5f, uPos.y - r * 0.25f}, (Vector2){uPos.x - r * 0.3f, uPos.y - r * 0.65f}, LIME);
                DrawLineV((Vector2){uPos.x + r * 0.5f, uPos.y - r * 0.25f}, (Vector2){uPos.x + r * 0.3f, uPos.y - r * 0.65f}, LIME);
                DrawLineV((Vector2){uPos.x - r * 0.3f, uPos.y - r * 0.65f}, (Vector2){uPos.x + r * 0.3f, uPos.y - r * 0.65f}, LIME);
            }

            for (int i = 0; i < MAX_BULLETS; i++)
            {
                if (bullets[i].active)
                {
                    Color bCol = bullets[i].fromEnemy ? LIME : ((ship.rapidFireTimer > 0.0f) ? GOLD : YELLOW);
                    DrawCircleV(Vector2Add(bullets[i].position, cameraOffset), bullets[i].radius, bCol);
                }
            }

            DrawAsteroids(asteroids, cameraOffset);

            // HUD
            DrawText(TextFormat("SCORE: %d", score), 15, 12, 20, RAYWHITE);
            DrawText(TextFormat("BEST: %d", highScore), 15, 36, 16, GRAY);
            DrawText(TextFormat("WAVE %d", wave), SCREEN_WIDTH / 2 - 40, 12, 20, SKYBLUE);

            if (ship.hyperspaceCooldown <= 0.0f)
            {
                DrawText("[SHIFT] WARP READY", 15, SCREEN_HEIGHT - 26, 14, VIOLET);
            }
            else
            {
                DrawText(TextFormat("WARP: %.1fs", ship.hyperspaceCooldown), 15, SCREEN_HEIGHT - 26, 14, DARKGRAY);
            }

            if (ship.rapidFireTimer > 0.0f)
            {
                DrawText(TextFormat("RAPID FIRE: %.1fs", ship.rapidFireTimer), SCREEN_WIDTH - 165, SCREEN_HEIGHT - 26, 14, GOLD);
            }

            for (int l = 0; l < ship.lives; l++)
            {
                Vector2 iconPos = {(float)(SCREEN_WIDTH - 25 - (l * 24)), 22.0f};
                DrawTriangleLines(
                    (Vector2){iconPos.x, iconPos.y - 10},
                    (Vector2){iconPos.x - 7, iconPos.y + 8},
                    (Vector2){iconPos.x + 7, iconPos.y + 8},
                    RAYWHITE);
            }

            // Pause Overlay
            if (currentScreen == SCREEN_PAUSED)
            {
                DrawRectangle(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, Fade(BLACK, 0.65f));
                DrawRectangleLines(SCREEN_WIDTH / 2 - 160, SCREEN_HEIGHT / 2 - 80, 320, 160, SKYBLUE);
                DrawText("PAUSED", SCREEN_WIDTH / 2 - MeasureText("PAUSED", 36) / 2, SCREEN_HEIGHT / 2 - 55, 36, SKYBLUE);
                DrawText("[P] Resume Game", SCREEN_WIDTH / 2 - MeasureText("[P] Resume Game", 20) / 2, SCREEN_HEIGHT / 2, 20, RAYWHITE);
                DrawText("[M] Title Screen", SCREEN_WIDTH / 2 - MeasureText("[M] Title Screen", 20) / 2, SCREEN_HEIGHT / 2 + 32, 20, LIGHTGRAY);
            }

            // Game Over Overlay
            if (currentScreen == SCREEN_GAMEOVER)
            {
                DrawText("GAME OVER", SCREEN_WIDTH / 2 - MeasureText("GAME OVER", 36) / 2, SCREEN_HEIGHT / 2 - 45, 36, RED);
                DrawText("Press [R] to Play Again", SCREEN_WIDTH / 2 - MeasureText("Press [R] to Play Again", 20) / 2, SCREEN_HEIGHT / 2 + 5, 20, RAYWHITE);
                DrawText("Press [M] for Title Screen", SCREEN_WIDTH / 2 - MeasureText("Press [M] for Title Screen", 18) / 2, SCREEN_HEIGHT / 2 + 36, 18, GRAY);
            }
        }
        EndDrawing();
    }

    UnloadGameAudio(audio);
    CloseAudioDevice();
    CloseWindow();
    return 0;
}

#include <SDL2/SDL.h>
#include <ctype.h>
#include <math.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

/* Window and gameplay constants */
#define WINDOW_WIDTH        800
#define WINDOW_HEIGHT       600
#define PADDLE_WIDTH        16
#define PADDLE_HEIGHT       100
#define PADDLE_MARGIN       30
#define PADDLE_SPEED        480.0f

#define BALL_SIZE           16
#define BASE_BALL_SPEED     360.0f
#define MAX_BALL_SPEED      920.0f
#define SPEED_ACCEL_PER_SEC 28.0f   /* Continuous speed increase over time */
#define IMPACT_SPEED_BOOST  22.0f   /* Extra speed kick on paddle hit */
#define MAX_BOUNCE_ANGLE    (60.0f * (float)M_PI / 180.0f)

#define SERVE_DELAY_SEC     0.85f
#define PHYSICS_SUBSTEPS    4
#define WIN_SCORE           10

typedef enum {
    AI_EASY = 0,
    AI_MEDIUM = 1,
    AI_HARD = 2,
    AI_DIFF_COUNT = 3
} AIDifficulty;

typedef enum {
    MENU_RESUME = 0,
    MENU_MODE,
    MENU_AI_DIFF,
    MENU_RESTART,
    MENU_QUIT,
    MENU_COUNT
} MenuItem;

typedef struct {
    float x, y;
    float w, h;
    float vy;
} Paddle;

typedef struct {
    float x, y;
    float size;
    float vx, vy;
    float speed;
} Ball;

typedef struct {
    bool enabled;
    AIDifficulty diff;
    float targetY;
    float aimError;
    float reactionTimer;
} AIController;

/* ---------------- Built-in 5x5 Pixel Bitmap Font ---------------- */

static const uint8_t *get_glyph(char ch) {
    static const uint8_t SPACE[5]  = { 0,  0,  0,  0,  0};
    static const uint8_t COLON[5]  = { 0,  4,  0,  4,  0};
    static const uint8_t DASH[5]   = { 0,  0, 14,  0,  0};
    static const uint8_t SLASH[5]  = { 1,  2,  4,  8, 16};
    static const uint8_t LT[5]     = { 2,  4,  8,  4,  2};
    static const uint8_t GT[5]     = { 8,  4,  2,  4,  8};
    static const uint8_t EXCL[5]   = { 4,  4,  4,  0,  4};

    static const uint8_t DIGITS[10][5] = {
        {14, 19, 21, 25, 14}, /* 0 */
        { 4, 12,  4,  4, 14}, /* 1 */
        {14, 17,  6,  8, 31}, /* 2 */
        {30,  1, 14,  1, 30}, /* 3 */
        {18, 18, 31,  2,  2}, /* 4 */
        {31, 16, 30,  1, 30}, /* 5 */
        {14, 16, 30, 17, 14}, /* 6 */
        {31,  1,  2,  4,  8}, /* 7 */
        {14, 17, 14, 17, 14}, /* 8 */
        {14, 17, 15,  1, 14}  /* 9 */
    };

    static const uint8_t LETTERS[26][5] = {
        {14, 17, 31, 17, 17}, /* A */
        {30, 17, 30, 17, 30}, /* B */
        {15, 16, 16, 16, 15}, /* C */
        {30, 17, 17, 17, 30}, /* D */
        {31, 16, 30, 16, 31}, /* E */
        {31, 16, 30, 16, 16}, /* F */
        {15, 16, 23, 17, 14}, /* G */
        {17, 17, 31, 17, 17}, /* H */
        {31,  4,  4,  4, 31}, /* I */
        { 7,  2,  2, 18, 12}, /* J */
        {17, 18, 28, 18, 17}, /* K */
        {16, 16, 16, 16, 31}, /* L */
        {17, 27, 21, 17, 17}, /* M */
        {17, 25, 21, 19, 17}, /* N */
        {14, 17, 17, 17, 14}, /* O */
        {30, 17, 30, 16, 16}, /* P */
        {14, 17, 21, 18, 13}, /* Q */
        {30, 17, 30, 18, 17}, /* R */
        {15, 16, 14,  1, 30}, /* S */
        {31,  4,  4,  4,  4}, /* T */
        {17, 17, 17, 17, 14}, /* U */
        {17, 17, 17, 10,  4}, /* V */
        {17, 17, 21, 27, 17}, /* W */
        {17, 10,  4, 10, 17}, /* X */
        {17, 10,  4,  4,  4}, /* Y */
        {31,  2,  4,  8, 31}  /* Z */
    };

    unsigned char uc = (unsigned char)ch;
    if (uc >= 'a' && uc <= 'z') uc = (unsigned char)toupper(uc);
    if (uc >= 'A' && uc <= 'Z') return LETTERS[uc - 'A'];
    if (uc >= '0' && uc <= '9') return DIGITS[uc - '0'];

    switch (uc) {
        case ':': return COLON;
        case '-': return DASH;
        case '/': return SLASH;
        case '<': return LT;
        case '>': return GT;
        case '!': return EXCL;
        default:  return SPACE;
    }
}

static void draw_text_centered(SDL_Renderer *r, const char *text,
                               int centerX, int y, int scale) {
    int len = (int)strlen(text);
    if (len == 0) return;

    int charW = 5 * scale;
    int gap   = scale;
    int totalW = len * charW + (len - 1) * gap;
    int startX = centerX - totalW / 2;

    for (int i = 0; i < len; i++) {
        const uint8_t *glyph = get_glyph(text[i]);
        int gx = startX + i * (charW + gap);
        for (int row = 0; row < 5; row++) {
            for (int col = 0; col < 5; col++) {
                if (glyph[row] & (1 << (4 - col))) {
                    SDL_Rect px = { gx + col * scale, y + row * scale, scale, scale };
                    SDL_RenderFillRect(r, &px);
                }
            }
        }
    }
}

static void draw_number_centered(SDL_Renderer *r, int value,
                                 int centerX, int y, int scale) {
    char buf[16];
    snprintf(buf, sizeof(buf), "%d", value);
    draw_text_centered(r, buf, centerX, y, scale);
}

/* ---------------- Physics & AI Helpers ---------------- */

static bool rects_overlap(float ax, float ay, float aw, float ah,
                          float bx, float by, float bw, float bh) {
    return (ax < bx + bw) && (ax + aw > bx) &&
           (ay < by + bh) && (ay + ah > by);
}

static float rand_range(float minVal, float maxVal) {
    float t = (float)rand() / (float)RAND_MAX;
    return minVal + t * (maxVal - minVal);
}

static void reset_ball(Ball *ball, int serveDir) {
    ball->size = BALL_SIZE;
    ball->x = (WINDOW_WIDTH - ball->size) * 0.5f;
    ball->y = (WINDOW_HEIGHT - ball->size) * 0.5f;
    ball->speed = BASE_BALL_SPEED;

    float angle = rand_range(-30.0f, 30.0f) * ((float)M_PI / 180.0f);
    ball->vx = (float)serveDir * ball->speed * cosf(angle);
    ball->vy = ball->speed * sinf(angle);
}

static void reset_match(Paddle *left, Paddle *right, Ball *ball, AIController *ai,
                        int *leftScore, int *rightScore, int *winner, float *serveTimer) {
    *leftScore = 0;
    *rightScore = 0;
    *winner = 0;
    left->y  = (WINDOW_HEIGHT - left->h) * 0.5f;
    right->y = (WINDOW_HEIGHT - right->h) * 0.5f;
    left->vy = 0.0f;
    right->vy = 0.0f;
    ai->targetY = WINDOW_HEIGHT * 0.5f;
    ai->aimError = 0.0f;
    ai->reactionTimer = 0.0f;
    reset_ball(ball, (rand() % 2 == 0) ? 1 : -1);
    *serveTimer = SERVE_DELAY_SEC;
}

static void handle_paddle_collision(Ball *ball, const Paddle *paddle, bool isLeft) {
    if (isLeft && ball->vx > 0.0f) return;
    if (!isLeft && ball->vx < 0.0f) return;

    if (!rects_overlap(ball->x, ball->y, ball->size, ball->size,
                       paddle->x, paddle->y, paddle->w, paddle->h)) {
        return;
    }

    /* Separate ball from paddle to prevent sticking */
    ball->x = isLeft ? (paddle->x + paddle->w) : (paddle->x - ball->size);

    /* Offset from paddle center (-1 = top edge, 0 = center, +1 = bottom edge) */
    float paddleCenter = paddle->y + paddle->h * 0.5f;
    float ballCenter   = ball->y + ball->size * 0.5f;
    float rel = (ballCenter - paddleCenter) / (paddle->h * 0.5f);

    /* Slight spin transfer from paddle movement */
    rel += (paddle->vy / PADDLE_SPEED) * 0.20f;
    if (rel < -1.0f) rel = -1.0f;
    if (rel >  1.0f) rel =  1.0f;

    float bounceAngle = rel * MAX_BOUNCE_ANGLE;
    ball->speed = fminf(ball->speed + IMPACT_SPEED_BOOST, MAX_BALL_SPEED);

    float dirX = isLeft ? 1.0f : -1.0f;
    ball->vx = dirX * ball->speed * cosf(bounceAngle);
    ball->vy = ball->speed * sinf(bounceAngle);
}

/* Predicts where the ball center Y will cross the AI paddle's X line */
static float predict_ball_impact_y(const Ball *ball, const Paddle *aiPaddle) {
    float distX = (aiPaddle->x - ball->size) - ball->x;
    if (distX <= 0.0f || ball->vx <= 1.0f) {
        return ball->y + ball->size * 0.5f;
    }

    float timeToHit = distX / ball->vx;
    float rawY = ball->y + ball->vy * timeToHit;

    /* Fold bounces across top (0) and bottom (maxY) walls */
    float maxY = (float)WINDOW_HEIGHT - ball->size;
    float period = 2.0f * maxY;
    float wrapped = fmodf(rawY, period);
    if (wrapped < 0.0f) wrapped += period;
    float impactTopY = (wrapped > maxY) ? (period - wrapped) : wrapped;

    return impactTopY + ball->size * 0.5f;
}

static void update_ai_paddle(AIController *ai, Paddle *paddle,
                             const Ball *ball, float serveTimer, float dt) {
    float maxSpeed = 380.0f;
    float reactionInterval = 0.12f;
    float maxError = 22.0f;

    if (ai->diff == AI_EASY) {
        maxSpeed = 270.0f;
        reactionInterval = 0.22f;
        maxError = 40.0f;
    } else if (ai->diff == AI_MEDIUM) {
        maxSpeed = 385.0f;
        reactionInterval = 0.11f;
        maxError = 20.0f;
    } else { /* AI_HARD */
        maxSpeed = 480.0f;
        reactionInterval = 0.05f;
        maxError = 10.0f;
    }

    ai->reactionTimer -= dt;
    if (ai->reactionTimer <= 0.0f) {
        ai->reactionTimer = reactionInterval;
        ai->aimError = rand_range(-maxError, maxError);

        if (serveTimer > 0.0f || ball->vx <= 0.0f) {
            /* Drift back toward the center while waiting */
            ai->targetY = WINDOW_HEIGHT * 0.5f + ai->aimError * 0.4f;
        } else if (ai->diff == AI_EASY) {
            /* Easy chases current ball position with lag */
            ai->targetY = ball->y + ball->size * 0.5f + ai->aimError;
        } else if (ai->diff == AI_MEDIUM) {
            /* Medium predicts once ball passes midfield */
            if (ball->x > WINDOW_WIDTH * 0.42f) {
                ai->targetY = predict_ball_impact_y(ball, paddle) + ai->aimError;
            } else {
                ai->targetY = ball->y + ball->size * 0.5f + ai->aimError;
            }
        } else {
            /* Hard predicts full wall-bounce trajectory immediately */
            ai->targetY = predict_ball_impact_y(ball, paddle) + ai->aimError;
        }
    }

    float paddleCenter = paddle->y + paddle->h * 0.5f;
    float diff = ai->targetY - paddleCenter;
    const float deadzone = 7.0f;

    if (fabsf(diff) <= deadzone) {
        paddle->vy = 0.0f;
    } else {
        float dir = (diff > 0.0f) ? 1.0f : -1.0f;
        float desiredSpeed = fminf(maxSpeed, fabsf(diff) * 9.0f);
        paddle->vy = dir * desiredSpeed;
    }
}

/* ---------------- UI Rendering ---------------- */

static const char *ai_diff_name(AIDifficulty diff) {
    switch (diff) {
        case AI_EASY:   return "EASY";
        case AI_MEDIUM: return "MEDIUM";
        case AI_HARD:   return "HARD";
        default:        return "MEDIUM";
    }
}

static void update_window_title(SDL_Window *win, int leftScore, int rightScore,
                                const AIController *ai, bool paused, int winner) {
    char title[128];
    const char *modeStr = ai->enabled ? ai_diff_name(ai->diff) : "2P";

    if (winner != 0) {
        const char *winText = (winner == 1)
            ? (ai->enabled ? "You Win" : "Left Wins")
            : (ai->enabled ? "AI Wins" : "Right Wins");
        snprintf(title, sizeof(title), "Ping Pong | %s (%d - %d)", winText, leftScore, rightScore);
    } else if (paused) {
        snprintf(title, sizeof(title), "Ping Pong | PAUSED | %d - %d", leftScore, rightScore);
    } else {
        snprintf(title, sizeof(title), "Ping Pong [%s] | %d - %d | Esc: Pause",
                 modeStr, leftScore, rightScore);
    }
    SDL_SetWindowTitle(win, title);
}

static void render_pause_menu(SDL_Renderer *r, const AIController *ai, int selected) {
    /* Dark translucent backdrop */
    SDL_SetRenderDrawColor(r, 10, 12, 18, 190);
    SDL_Rect overlay = { 0, 0, WINDOW_WIDTH, WINDOW_HEIGHT };
    SDL_RenderFillRect(r, &overlay);

    /* Centered dialog box */
    SDL_Rect box = { 165, 115, 470, 370 };
    SDL_SetRenderDrawColor(r, 26, 30, 44, 248);
    SDL_RenderFillRect(r, &box);
    SDL_SetRenderDrawColor(r, 95, 110, 145, 255);
    SDL_RenderDrawRect(r, &box);

    /* Menu Title */
    SDL_SetRenderDrawColor(r, 240, 244, 255, 255);
    draw_text_centered(r, "PAUSED", WINDOW_WIDTH / 2, 142, 6);

    /* Divider */
    SDL_SetRenderDrawColor(r, 60, 68, 92, 255);
    SDL_Rect divider = { box.x + 30, 188, box.w - 60, 2 };
    SDL_RenderFillRect(r, &divider);

    /* Menu entries */
    char labels[MENU_COUNT][40];
    snprintf(labels[MENU_RESUME],  sizeof(labels[0]), "RESUME");
    snprintf(labels[MENU_MODE],    sizeof(labels[0]), "< MODE: %s >",
             ai->enabled ? "1P VS AI" : "2P LOCAL");
    snprintf(labels[MENU_AI_DIFF], sizeof(labels[0]), "< AI LEVEL: %s >",
             ai_diff_name(ai->diff));
    snprintf(labels[MENU_RESTART], sizeof(labels[0]), "RESTART MATCH");
    snprintf(labels[MENU_QUIT],    sizeof(labels[0]), "QUIT GAME");

    int startY = 212;
    int rowHeight = 44;

    for (int i = 0; i < MENU_COUNT; i++) {
        int rowY = startY + i * rowHeight;
        bool isSel = (i == selected);
        bool dimmed = (i == MENU_AI_DIFF && !ai->enabled);

        if (isSel) {
            SDL_Rect hi = { box.x + 28, rowY - 8, box.w - 56, 32 };
            SDL_SetRenderDrawColor(r, 55, 95, 145, 220);
            SDL_RenderFillRect(r, &hi);
            SDL_SetRenderDrawColor(r, 110, 200, 255, 255);
            SDL_RenderDrawRect(r, &hi);
        }

        if (dimmed) {
            SDL_SetRenderDrawColor(r, 105, 112, 130, 255);
        } else if (isSel) {
            SDL_SetRenderDrawColor(r, 255, 255, 255, 255);
        } else {
            SDL_SetRenderDrawColor(r, 185, 195, 215, 255);
        }

        draw_text_centered(r, labels[i], WINDOW_WIDTH / 2, rowY, 3);
    }

    /* Controls hint */
    SDL_SetRenderDrawColor(r, 130, 140, 165, 255);
    draw_text_centered(r, "W/S MOVE   A/D CHANGE   ENTER OK", WINDOW_WIDTH / 2, 450, 2);
}

static void render_winner_overlay(SDL_Renderer *r, int winner, const AIController *ai) {
    SDL_SetRenderDrawColor(r, 10, 12, 18, 175);
    SDL_Rect overlay = { 0, 0, WINDOW_WIDTH, WINDOW_HEIGHT };
    SDL_RenderFillRect(r, &overlay);

    SDL_Rect box = { 180, 200, 440, 200 };
    SDL_SetRenderDrawColor(r, 26, 30, 44, 248);
    SDL_RenderFillRect(r, &box);
    SDL_SetRenderDrawColor(r, 255, 210, 60, 255);
    SDL_RenderDrawRect(r, &box);

    const char *msg = (winner == 1)
        ? (ai->enabled ? "YOU WIN!" : "LEFT WINS!")
        : (ai->enabled ? "AI WINS!" : "RIGHT WINS!");

    SDL_SetRenderDrawColor(r, 255, 215, 80, 255);
    draw_text_centered(r, msg, WINDOW_WIDTH / 2, 232, 5);

    SDL_SetRenderDrawColor(r, 220, 225, 240, 255);
    draw_text_centered(r, "ENTER OR R - PLAY AGAIN", WINDOW_WIDTH / 2, 305, 2);
    SDL_SetRenderDrawColor(r, 150, 160, 185, 255);
    draw_text_centered(r, "ESC - PAUSE MENU", WINDOW_WIDTH / 2, 342, 2);
}

/* ---------------- Main Loop ---------------- */

int main(int argc, char *argv[]) {
    (void)argc;
    (void)argv;
    srand((unsigned int)time(NULL));

    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        fprintf(stderr, "SDL_Init failed: %s\n", SDL_GetError());
        return 1;
    }

    SDL_Window *window = SDL_CreateWindow(
        "Ping Pong",
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
        WINDOW_WIDTH, WINDOW_HEIGHT,
        SDL_WINDOW_SHOWN
    );
    if (!window) {
        fprintf(stderr, "SDL_CreateWindow failed: %s\n", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    SDL_Renderer *renderer = SDL_CreateRenderer(
        window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC
    );
    if (!renderer) {
        fprintf(stderr, "SDL_CreateRenderer failed: %s\n", SDL_GetError());
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }
    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);

    Paddle leftPaddle = {
        .x = PADDLE_MARGIN,
        .y = (WINDOW_HEIGHT - PADDLE_HEIGHT) * 0.5f,
        .w = PADDLE_WIDTH,
        .h = PADDLE_HEIGHT,
        .vy = 0.0f
    };

    Paddle rightPaddle = {
        .x = WINDOW_WIDTH - PADDLE_MARGIN - PADDLE_WIDTH,
        .y = (WINDOW_HEIGHT - PADDLE_HEIGHT) * 0.5f,
        .w = PADDLE_WIDTH,
        .h = PADDLE_HEIGHT,
        .vy = 0.0f
    };

    AIController ai = {
        .enabled = true,
        .diff = AI_MEDIUM,
        .targetY = WINDOW_HEIGHT * 0.5f,
        .aimError = 0.0f,
        .reactionTimer = 0.0f
    };

    Ball ball;
    int leftScore = 0;
    int rightScore = 0;
    int winner = 0;
    bool paused = false;
    int menuIndex = MENU_RESUME;
    float serveTimer = SERVE_DELAY_SEC;

    reset_ball(&ball, (rand() % 2 == 0) ? 1 : -1);
    update_window_title(window, leftScore, rightScore, &ai, paused, winner);

    uint64_t prevCounter = SDL_GetPerformanceCounter();
    const double perfFreq = (double)SDL_GetPerformanceFrequency();

    bool running = true;
    while (running) {
        /* 1. Process events */
        SDL_Event e;
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_QUIT) {
                running = false;
            } else if (e.type == SDL_KEYDOWN && !e.key.repeat) {
                SDL_Keycode key = e.key.keysym.sym;

                if (paused) {
                    if (key == SDLK_ESCAPE || key == SDLK_p) {
                        paused = false;
                        update_window_title(window, leftScore, rightScore, &ai, paused, winner);
                    } else if (key == SDLK_UP || key == SDLK_w) {
                        menuIndex = (menuIndex + MENU_COUNT - 1) % MENU_COUNT;
                    } else if (key == SDLK_DOWN || key == SDLK_s) {
                        menuIndex = (menuIndex + 1) % MENU_COUNT;
                    } else if (key == SDLK_LEFT || key == SDLK_a) {
                        if (menuIndex == MENU_MODE) {
                            ai.enabled = !ai.enabled;
                            update_window_title(window, leftScore, rightScore, &ai, paused, winner);
                        } else if (menuIndex == MENU_AI_DIFF) {
                            ai.diff = (AIDifficulty)((ai.diff + AI_DIFF_COUNT - 1) % AI_DIFF_COUNT);
                            update_window_title(window, leftScore, rightScore, &ai, paused, winner);
                        }
                    } else if (key == SDLK_RIGHT || key == SDLK_d) {
                        if (menuIndex == MENU_MODE) {
                            ai.enabled = !ai.enabled;
                            update_window_title(window, leftScore, rightScore, &ai, paused, winner);
                        } else if (menuIndex == MENU_AI_DIFF) {
                            ai.diff = (AIDifficulty)((ai.diff + 1) % AI_DIFF_COUNT);
                            update_window_title(window, leftScore, rightScore, &ai, paused, winner);
                        }
                    } else if (key == SDLK_RETURN || key == SDLK_KP_ENTER || key == SDLK_SPACE) {
                        if (menuIndex == MENU_RESUME) {
                            if (winner != 0) {
                                reset_match(&leftPaddle, &rightPaddle, &ball, &ai,
                                            &leftScore, &rightScore, &winner, &serveTimer);
                            }
                            paused = false;
                        } else if (menuIndex == MENU_MODE) {
                            ai.enabled = !ai.enabled;
                        } else if (menuIndex == MENU_AI_DIFF) {
                            ai.diff = (AIDifficulty)((ai.diff + 1) % AI_DIFF_COUNT);
                        } else if (menuIndex == MENU_RESTART) {
                            reset_match(&leftPaddle, &rightPaddle, &ball, &ai,
                                        &leftScore, &rightScore, &winner, &serveTimer);
                            paused = false;
                        } else if (menuIndex == MENU_QUIT) {
                            running = false;
                        }
                        update_window_title(window, leftScore, rightScore, &ai, paused, winner);
                    }
                } else if (winner != 0) {
                    if (key == SDLK_RETURN || key == SDLK_KP_ENTER || key == SDLK_r) {
                        reset_match(&leftPaddle, &rightPaddle, &ball, &ai,
                                    &leftScore, &rightScore, &winner, &serveTimer);
                        update_window_title(window, leftScore, rightScore, &ai, paused, winner);
                    } else if (key == SDLK_ESCAPE || key == SDLK_p) {
                        paused = true;
                        menuIndex = MENU_RESTART;
                        update_window_title(window, leftScore, rightScore, &ai, paused, winner);
                    }
                } else {
                    if (key == SDLK_ESCAPE || key == SDLK_p || key == SDLK_SPACE) {
                        paused = true;
                        menuIndex = MENU_RESUME;
                        update_window_title(window, leftScore, rightScore, &ai, paused, winner);
                    } else if (key == SDLK_r) {
                        reset_match(&leftPaddle, &rightPaddle, &ball, &ai,
                                    &leftScore, &rightScore, &winner, &serveTimer);
                        update_window_title(window, leftScore, rightScore, &ai, paused, winner);
                    }
                }
            }
        }

        /* 2. Compute frame delta time */
        uint64_t now = SDL_GetPerformanceCounter();
        float dt = (float)((double)(now - prevCounter) / perfFreq);
        prevCounter = now;
        if (dt > 0.05f) dt = 0.05f;

        /* 3. Update gameplay */
        if (!paused && winner == 0) {
            const uint8_t *keys = SDL_GetKeyboardState(NULL);

            /* Left paddle: W/S (or Up/Down as well when playing vs AI) */
            leftPaddle.vy = 0.0f;
            if (keys[SDL_SCANCODE_W] || (ai.enabled && keys[SDL_SCANCODE_UP])) {
                leftPaddle.vy -= PADDLE_SPEED;
            }
            if (keys[SDL_SCANCODE_S] || (ai.enabled && keys[SDL_SCANCODE_DOWN])) {
                leftPaddle.vy += PADDLE_SPEED;
            }

            /* Right paddle: AI or Player 2 (Up/Down) */
            if (ai.enabled) {
                update_ai_paddle(&ai, &rightPaddle, &ball, serveTimer, dt);
            } else {
                rightPaddle.vy = 0.0f;
                if (keys[SDL_SCANCODE_UP])   rightPaddle.vy -= PADDLE_SPEED;
                if (keys[SDL_SCANCODE_DOWN]) rightPaddle.vy += PADDLE_SPEED;
            }

            /* Move and clamp paddles */
            leftPaddle.y  += leftPaddle.vy * dt;
            rightPaddle.y += rightPaddle.vy * dt;

            if (leftPaddle.y < 0.0f) leftPaddle.y = 0.0f;
            if (leftPaddle.y + leftPaddle.h > WINDOW_HEIGHT)
                leftPaddle.y = WINDOW_HEIGHT - leftPaddle.h;

            if (rightPaddle.y < 0.0f) rightPaddle.y = 0.0f;
            if (rightPaddle.y + rightPaddle.h > WINDOW_HEIGHT)
                rightPaddle.y = WINDOW_HEIGHT - rightPaddle.h;

            /* Serve delay or active ball physics */
            if (serveTimer > 0.0f) {
                serveTimer -= dt;
            } else {
                float subDt = dt / (float)PHYSICS_SUBSTEPS;
                for (int step = 0; step < PHYSICS_SUBSTEPS; step++) {
                    if (ball.speed < MAX_BALL_SPEED) {
                        float oldSpeed = ball.speed;
                        ball.speed = fminf(ball.speed + SPEED_ACCEL_PER_SEC * subDt,
                                           MAX_BALL_SPEED);
                        float scale = ball.speed / oldSpeed;
                        ball.vx *= scale;
                        ball.vy *= scale;
                    }

                    ball.x += ball.vx * subDt;
                    ball.y += ball.vy * subDt;

                    if (ball.y <= 0.0f) {
                        ball.y = 0.0f;
                        ball.vy = fabsf(ball.vy);
                    } else if (ball.y + ball.size >= WINDOW_HEIGHT) {
                        ball.y = WINDOW_HEIGHT - ball.size;
                        ball.vy = -fabsf(ball.vy);
                    }

                    handle_paddle_collision(&ball, &leftPaddle, true);
                    handle_paddle_collision(&ball, &rightPaddle, false);
                }

                /* Scoring */
                if (ball.x + ball.size < 0.0f) {
                    rightScore++;
                    if (rightScore >= WIN_SCORE) {
                        winner = 2;
                    } else {
                        reset_ball(&ball, -1);
                        serveTimer = SERVE_DELAY_SEC;
                    }
                    update_window_title(window, leftScore, rightScore, &ai, paused, winner);
                } else if (ball.x > WINDOW_WIDTH) {
                    leftScore++;
                    if (leftScore >= WIN_SCORE) {
                        winner = 1;
                    } else {
                        reset_ball(&ball, 1);
                        serveTimer = SERVE_DELAY_SEC;
                    }
                    update_window_title(window, leftScore, rightScore, &ai, paused, winner);
                }
            }
        }

        /* 4. Render frame */
        SDL_SetRenderDrawColor(renderer, 18, 20, 28, 255);
        SDL_RenderClear(renderer);

        /* Center dashed line */
        SDL_SetRenderDrawColor(renderer, 70, 76, 95, 255);
        for (int y = 10; y < WINDOW_HEIGHT; y += 28) {
            SDL_Rect dash = { WINDOW_WIDTH / 2 - 2, y, 4, 16 };
            SDL_RenderFillRect(renderer, &dash);
        }

        /* Speed bar along the bottom */
        float speedRatio = (ball.speed - BASE_BALL_SPEED) / (MAX_BALL_SPEED - BASE_BALL_SPEED);
        if (speedRatio < 0.0f) speedRatio = 0.0f;
        if (speedRatio > 1.0f) speedRatio = 1.0f;
        SDL_SetRenderDrawColor(renderer,
                               (uint8_t)(80 + 175 * speedRatio),
                               (uint8_t)(220 - 150 * speedRatio),
                               100, 255);
        SDL_Rect speedBar = { 0, WINDOW_HEIGHT - 4, (int)(WINDOW_WIDTH * speedRatio), 4 };
        SDL_RenderFillRect(renderer, &speedBar);

        /* Side labels & scores */
        SDL_SetRenderDrawColor(renderer, 110, 120, 145, 255);
        draw_text_centered(renderer, "P1", WINDOW_WIDTH / 4, 14, 2);
        char rightLabel[24];
        if (ai.enabled) {
            snprintf(rightLabel, sizeof(rightLabel), "AI - %s", ai_diff_name(ai.diff));
        } else {
            snprintf(rightLabel, sizeof(rightLabel), "P2");
        }
        draw_text_centered(renderer, rightLabel, (WINDOW_WIDTH * 3) / 4, 14, 2);

        SDL_SetRenderDrawColor(renderer, 220, 225, 240, 255);
        draw_number_centered(renderer, leftScore,  WINDOW_WIDTH / 4,       36, 9);
        draw_number_centered(renderer, rightScore, (WINDOW_WIDTH * 3) / 4, 36, 9);

        /* Paddles */
        if (winner == 1) SDL_SetRenderDrawColor(renderer, 255, 210, 60, 255);
        else             SDL_SetRenderDrawColor(renderer, 90, 200, 255, 255);
        SDL_Rect lRect = { (int)leftPaddle.x, (int)leftPaddle.y, (int)leftPaddle.w, (int)leftPaddle.h };
        SDL_RenderFillRect(renderer, &lRect);

        if (winner == 2) SDL_SetRenderDrawColor(renderer, 255, 210, 60, 255);
        else             SDL_SetRenderDrawColor(renderer, 255, 110, 120, 255);
        SDL_Rect rRect = { (int)rightPaddle.x, (int)rightPaddle.y, (int)rightPaddle.w, (int)rightPaddle.h };
        SDL_RenderFillRect(renderer, &rRect);

        /* Ball */
        if (winner == 0) {
            SDL_SetRenderDrawColor(renderer, 245, 245, 250, 255);
            SDL_Rect bRect = { (int)ball.x, (int)ball.y, (int)ball.size, (int)ball.size };
            SDL_RenderFillRect(renderer, &bRect);
        }

        /* Overlays */
        if (paused) {
            render_pause_menu(renderer, &ai, menuIndex);
        } else if (winner != 0) {
            render_winner_overlay(renderer, winner, &ai);
        }

        SDL_RenderPresent(renderer);
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}
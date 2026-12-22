
#include <SDL.h>
#include <SDL_ttf.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20
#define CELL_SIZE 24
#define HUD_HEIGHT 48

#define WINDOW_WIDTH (WIDTH * CELL_SIZE)
#define WINDOW_HEIGHT (HEIGHT * CELL_SIZE + HUD_HEIGHT)

#define MAX_LENGTH (WIDTH * HEIGHT)

typedef struct {
    int x;
    int y;
} Point;

typedef enum {
    UP,
    DOWN,
    LEFT,
    RIGHT
} Direction;

/* Global game state */
Point snake[MAX_LENGTH];
Point fruit;

int snakeLength;
int score;
int gameOver;
int running;

Direction direction;
Direction nextDirection;

/* Function declarations */
void spawnFruit(void);
void resetGame(void);
void handleInput(SDL_Keycode key);
void updateGame(void);

void drawCell(SDL_Renderer *renderer, Point point,
              int red, int green, int blue);

void drawText(SDL_Renderer *renderer, TTF_Font *font,
              const char *text, int x, int y,
              SDL_Color color);

void renderGame(SDL_Renderer *renderer,
                SDL_Window *window,
                TTF_Font *font);

/* Spawn fruit in an unoccupied cell */
void spawnFruit(void)
{
    int occupied;

    do {
        occupied = 0;

        fruit.x = rand() % WIDTH;
        fruit.y = rand() % HEIGHT;

        for (int i = 0; i < snakeLength; i++) {
            if (snake[i].x == fruit.x &&
                snake[i].y == fruit.y) {
                occupied = 1;
                break;
            }
        }

    } while (occupied);
}

/* Reset game state */
void resetGame(void)
{
    snakeLength = 3;

    snake[0] = (Point){WIDTH / 2, HEIGHT / 2};
    snake[1] = (Point){WIDTH / 2 - 1, HEIGHT / 2};
    snake[2] = (Point){WIDTH / 2 - 2, HEIGHT / 2};

    direction = RIGHT;
    nextDirection = RIGHT;

    score = 0;
    gameOver = 0;

    spawnFruit();
}

/* Handle keyboard input */
void handleInput(SDL_Keycode key)
{
    if (key == SDLK_ESCAPE) {
        running = 0;
        return;
    }

    if (gameOver) {
        if (key == SDLK_r) {
            resetGame();
        }
        return;
    }

    switch (key) {
        case SDLK_UP:
        case SDLK_w:
            if (direction != DOWN)
                nextDirection = UP;
            break;

        case SDLK_DOWN:
        case SDLK_s:
            if (direction != UP)
                nextDirection = DOWN;
            break;

        case SDLK_LEFT:
        case SDLK_a:
            if (direction != RIGHT)
                nextDirection = LEFT;
            break;

        case SDLK_RIGHT:
        case SDLK_d:
            if (direction != LEFT)
                nextDirection = RIGHT;
            break;

        default:
            break;
    }
}

/* Update snake movement and collisions */
void updateGame(void)
{
    if (gameOver)
        return;

    direction = nextDirection;

    Point newHead = snake[0];

    switch (direction) {
        case UP:
            newHead.y--;
            break;

        case DOWN:
            newHead.y++;
            break;

        case LEFT:
            newHead.x--;
            break;

        case RIGHT:
            newHead.x++;
            break;
    }

    /* Wall collision */
    if (newHead.x < 0 || newHead.x >= WIDTH ||
        newHead.y < 0 || newHead.y >= HEIGHT) {
        gameOver = 1;
        return;
    }

    /* Check whether snake eats fruit */
    int eating = (
        newHead.x == fruit.x &&
        newHead.y == fruit.y
    );

    /* Body collision */
    int bodyLimit = eating ? snakeLength : snakeLength - 1;

    for (int i = 0; i < bodyLimit; i++) {
        if (newHead.x == snake[i].x &&
            newHead.y == snake[i].y) {
            gameOver = 1;
            return;
        }
    }

    /* Grow snake */
    if (eating && snakeLength < MAX_LENGTH)
        snakeLength++;

    /* Move body */
    for (int i = snakeLength - 1; i > 0; i--)
        snake[i] = snake[i - 1];

    snake[0] = newHead;

    /* Increase score */
    if (eating) {
        score += 10;
        spawnFruit();
    }
}

/* Draw one game cell */
void drawCell(SDL_Renderer *renderer, Point point,
              int red, int green, int blue)
{
    SDL_Rect rectangle = {
        point.x * CELL_SIZE + 2,
        HUD_HEIGHT + point.y * CELL_SIZE + 2,
        CELL_SIZE - 4,
        CELL_SIZE - 4
    };

    SDL_SetRenderDrawColor(renderer, red, green, blue, 255);
    SDL_RenderFillRect(renderer, &rectangle);
}

/* Render text using SDL_ttf */
void drawText(SDL_Renderer *renderer, TTF_Font *font,
              const char *text, int x, int y,
              SDL_Color color)
{
    SDL_Surface *surface = TTF_RenderText_Solid(
        font, text, color
    );

    if (surface == NULL)
        return;

    SDL_Texture *texture = SDL_CreateTextureFromSurface(
        renderer, surface
    );

    if (texture != NULL) {
        SDL_Rect destination = {
            x, y, surface->w, surface->h
        };

        SDL_RenderCopy(renderer, texture, NULL, &destination);
        SDL_DestroyTexture(texture);
    }

    SDL_FreeSurface(surface);
}

/* Render complete game */
void renderGame(SDL_Renderer *renderer,
                SDL_Window *window,
                TTF_Font *font)
{
    char title[100];

    if (gameOver) {
        snprintf(title, sizeof(title),
                 "DarkAngel Snake | GAME OVER | Score: %d | Press R to restart",
                 score);
    } else {
        snprintf(title, sizeof(title),
                 "DarkAngel Snake | Score: %d | WASD / Arrows | ESC to quit",
                 score);
    }

    SDL_SetWindowTitle(window, title);

    /* Background */
    SDL_SetRenderDrawColor(renderer, 12, 18, 30, 255);
    SDL_RenderClear(renderer);

    /* HUD background */
    SDL_Rect hud = {
        0, 0, WINDOW_WIDTH, HUD_HEIGHT
    };

    SDL_SetRenderDrawColor(renderer, 20, 29, 45, 255);
    SDL_RenderFillRect(renderer, &hud);

    /* Score */
    char scoreText[50];

    snprintf(scoreText, sizeof(scoreText),
             "SCORE: %d", score);

    SDL_Color white = {255, 255, 255, 255};

    drawText(renderer, font, scoreText, 15, 12, white);

    /* Game-over message */
    if (gameOver) {
        SDL_Color red = {255, 90, 90, 255};

        drawText(renderer, font,
                 "GAME OVER - PRESS R TO RESTART",
                 250, 12, red);
    }

    /* Grid */
    SDL_SetRenderDrawColor(renderer, 25, 34, 48, 255);

    for (int x = 0; x <= WINDOW_WIDTH; x += CELL_SIZE) {
        SDL_RenderDrawLine(
            renderer,
            x, HUD_HEIGHT,
            x, WINDOW_HEIGHT
        );
    }

    for (int y = 0; y <= HEIGHT * CELL_SIZE; y += CELL_SIZE) {
        SDL_RenderDrawLine(
            renderer,
            0, HUD_HEIGHT + y,
            WINDOW_WIDTH, HUD_HEIGHT + y
        );
    }

    /* Fruit */
    drawCell(renderer, fruit, 255, 65, 85);

    /* Snake body */
    for (int i = snakeLength - 1; i >= 1; i--) {
        drawCell(renderer, snake[i], 30, 180, 110);
    }

    /* Snake head */
    if (gameOver) {
        drawCell(renderer, snake[0], 255, 80, 80);
    } else {
        drawCell(renderer, snake[0], 100, 255, 150);
    }

    SDL_RenderPresent(renderer);
}

/* Main function */
int main(int argc, char *argv[])
{
    (void)argc;
    (void)argv;

    srand((unsigned int)time(NULL));

    /* Initialize SDL */
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_TIMER) != 0) {
        printf("SDL initialization failed: %s\n", SDL_GetError());
        return 1;
    }

    /* Initialize SDL_ttf */
    if (TTF_Init() == -1) {
        printf("SDL_ttf initialization failed: %s\n", TTF_GetError());
        SDL_Quit();
        return 1;
    }

    /* Load font */
    TTF_Font *font = TTF_OpenFont(
        "C:/Windows/Fonts/arial.ttf",
        22
    );

    if (font == NULL) {
        printf("Font loading failed: %s\n", TTF_GetError());
        TTF_Quit();
        SDL_Quit();
        return 1;
    }

    /* Create window */
    SDL_Window *window = SDL_CreateWindow(
        "DarkAngel Snake",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        WINDOW_WIDTH,
        WINDOW_HEIGHT,
        SDL_WINDOW_SHOWN
    );

    if (window == NULL) {
        printf("Window creation failed: %s\n", SDL_GetError());

        TTF_CloseFont(font);
        TTF_Quit();
        SDL_Quit();

        return 1;
    }

    /* Create renderer */
    SDL_Renderer *renderer = SDL_CreateRenderer(
        window,
        -1,
        SDL_RENDERER_ACCELERATED
    );

    if (renderer == NULL) {
        renderer = SDL_CreateRenderer(
            window,
            -1,
            SDL_RENDERER_SOFTWARE
        );
    }

    if (renderer == NULL) {
        printf("Renderer creation failed: %s\n", SDL_GetError());

        SDL_DestroyWindow(window);
        TTF_CloseFont(font);
        TTF_Quit();
        SDL_Quit();

        return 1;
    }

    /* Start game */
    running = 1;
    resetGame();

    Uint32 lastMove = SDL_GetTicks();
    const Uint32 moveDelay = 110;

    /* Main game loop */
    while (running) {
        SDL_Event event;

        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT)
                running = 0;

            if (event.type == SDL_KEYDOWN)
                handleInput(event.key.keysym.sym);
        }

        Uint32 currentTime = SDL_GetTicks();

        if (!gameOver &&
            currentTime - lastMove >= moveDelay) {
            updateGame();
            lastMove = currentTime;
        }

        renderGame(renderer, window, font);

        SDL_Delay(1);
    }

    /* Cleanup */
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);

    TTF_CloseFont(font);
    TTF_Quit();

    SDL_Quit();

    return 0;
}

/*
CONTROLS

W / UP ARROW       Move up
S / DOWN ARROW     Move down
A / LEFT ARROW     Move left
D / RIGHT ARROW    Move right

R                  Restart after game over
ESC                Exit
*/

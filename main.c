#include "raylib.h"
#include "raymath.h"
#include <stdio.h>

const int WINDOW_WIDTH = 800;
const int WINDOW_HEIGHT = 450;

const Vector2 PaddleBaseSize = (Vector2){10,80};
const Vector2 BallBaseSize = (Vector2){10,10};

Color BgColor = (Color){0,0,0};

// Paddle
typedef struct{
    Vector2 position;
    Vector2 size;
    float speed;

    int up_key;
    int down_key;

    int score;
}Paddle;

Paddle PADDLE_new(Vector2 start_position, int up_key,int down_key){
    Paddle new_paddle;
    new_paddle.size = PaddleBaseSize;
    new_paddle.position = start_position ;
    new_paddle.speed = 300;
    new_paddle.score = 0;

    new_paddle.up_key = up_key;
    new_paddle.down_key = down_key;
    return new_paddle;
};

void PADDLE_draw(Paddle *paddle) {
    DrawRectangleV(paddle->position, paddle->size, WHITE);
};

void PADDLE_update(Paddle *paddle, float delta){
    float dir = 0;

    if (IsKeyDown(paddle->up_key)) dir = 1;
    else if (IsKeyDown(paddle->down_key)) dir = -1;
    else dir =0;
    paddle->position.y += dir * paddle->speed * delta;

    if (paddle->position.y <=0) {
        paddle->position.y = 0;
    }else if (paddle->position.y + paddle->size.y >=WINDOW_HEIGHT) {
        paddle->position.y = WINDOW_HEIGHT - paddle->size.y;
    }
};

// Ball
typedef struct{
    Vector2 position;
    Vector2 size;
    float speed;
    Vector2 direction;
} Ball;


Ball BALL_new(){
    Ball ball;
    ball.size = BallBaseSize;
    ball.position = (Vector2){(WINDOW_WIDTH - ball.size.x)/2,(WINDOW_HEIGHT - ball.size.y)/2};
    ball.speed = 600;
    ball.direction = (Vector2){1,0};
    return ball;
};

void BALL_draw(Ball *ball){
    DrawRectangleV(ball->position, ball->size, WHITE);
};

void BALL_update(Ball *ball,float delta){
    Vector2 velocity = Vector2Scale(ball->direction, ball->speed*delta);
    ball->position =  Vector2Add(ball->position, velocity);
};

Rectangle GetRect(Vector2 position,Vector2 size) {
    return (Rectangle){
        position.x,
        position.y,
        size.x,
        size.y
    };
}

void bounce_from_paddle(Paddle *paddle,Ball *ball){
    ball->direction.x *= -1;
    float on_paddle_y = (ball->position.y+ball->size.y/2) - (paddle->position.y + paddle->size.y/2);
    float where = on_paddle_y/paddle->size.y;
    ball->direction.y = where;
    // printf("%f where %f\n",on_paddle_y,where);
}


int main() {
    InitWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "Pong Game");
    Paddle paddle1 = PADDLE_new((Vector2){WINDOW_WIDTH-20,(WINDOW_HEIGHT-PaddleBaseSize.y)/2.0 },KEY_DOWN,KEY_UP);
    Paddle paddle2 = PADDLE_new((Vector2){10,(WINDOW_HEIGHT-PaddleBaseSize.y)/2.0},KEY_S,KEY_W);

    SetTargetFPS(60);

    Ball ball = BALL_new();

    Font font = GetFontDefault();

    int last_player_touched = 0;

    while (!WindowShouldClose()) {
        float delta = GetFrameTime();

        PADDLE_update(&paddle1,delta);
        PADDLE_update(&paddle2,delta);

        BALL_update(&ball,delta);
        // read inputs

        BeginDrawing();
            ClearBackground(BgColor);

            PADDLE_draw(&paddle1);
            PADDLE_draw(&paddle2);

            BALL_draw(&ball);

            if (CheckCollisionRecs(GetRect(paddle1.position,paddle1.size), GetRect(ball.position, ball.size))) {
                bounce_from_paddle(&paddle1,&ball);
                last_player_touched = 1;
            };

            if (CheckCollisionRecs(GetRect(paddle2.position,paddle2.size), GetRect(ball.position, ball.size))) {
                bounce_from_paddle(&paddle2,&ball);
                last_player_touched = 2;
            };

            if (ball.position.y <= 0 || (ball.position.y + ball.size.y)>= WINDOW_HEIGHT)  {
                ball.direction.y *= -1;
            }

            if (ball.position.x <= 0 || ball.position.x + ball.size.x >=WINDOW_WIDTH){
                if (last_player_touched == 1){
                    paddle1.score += 1;
                }else if (last_player_touched == 2) {
                    paddle2.score += 1;
                }
                ball.position = (Vector2){WINDOW_WIDTH/2,WINDOW_HEIGHT/2};
                ball.direction.y = 0;
                ball.direction.x *= -1;
                // char* text = "YOU LOST";
                // int font_size = 24;
                // Vector2 text_size = MeasureTextEx(font,text, font_size,font_size*.1f);
                // DrawText(text, (WINDOW_WIDTH-text_size.x)/2, (WINDOW_HEIGHT-text_size.y)/2, font_size, WHITE);
            }

            DrawText(TextFormat("%d",paddle1.score), WINDOW_WIDTH-100, 20, 30, RAYWHITE);
            DrawText(TextFormat("%d",paddle2.score), 100, 20, 30, RAYWHITE);

            DrawFPS(0, 0);
        EndDrawing();
    }
    return 0;
};

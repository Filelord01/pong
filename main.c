#include "raylib.h"

const int WINDOW_WIDTH = 800;
const int WINDOW_HEIGHT = 450;

const Vector2 PaddleBaseSize = (Vector2){10,60};

Color BgColor = (Color){0,0,0};

typedef struct{
    Vector2 position;
    Vector2 size;
    float speed;

    int up_key;
    int down_key;
}Paddle;

Paddle PADDLE_new(Vector2 start_position, int up_key,int down_key){
    Paddle new_paddle;
    new_paddle.size = PaddleBaseSize;
    new_paddle.position = start_position ;
    new_paddle.speed = 150;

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
}

int main() {
    InitWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "Pong Game");
    Paddle paddle1 = PADDLE_new((Vector2){WINDOW_WIDTH-20,(WINDOW_HEIGHT-PaddleBaseSize.y)/2.0 },KEY_DOWN,KEY_UP);
    Paddle paddle2 = PADDLE_new((Vector2){20,(WINDOW_HEIGHT-PaddleBaseSize.y)/2.0},KEY_S,KEY_W);


    while (!WindowShouldClose()) {
        float delta = GetFrameTime();

        PADDLE_update(&paddle1,delta);
        PADDLE_update(&paddle2,delta);
        // read inputs

        BeginDrawing();
            DrawFPS(0, 0);
            ClearBackground(BgColor);

            PADDLE_draw(&paddle1);
            PADDLE_draw(&paddle2);
        EndDrawing();
    }
    return 0;
}

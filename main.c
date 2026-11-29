#include "raylib.h"
#include "stdio.h"

const int WIDTH = 800;
const int HEIGHT = 450;

Color BgColor = (Color){0,0,0};

typedef struct{
    Vector2 position;
    Vector2 size;
    float speed;
}Paddle;

void PADDLE_draw(Paddle *paddle) {
    DrawRectangleV(paddle->position, paddle->size, WHITE);
};

Paddle PADDLE_new(Vector2 size){
    Paddle new_paddle;
    new_paddle.size = size;
    new_paddle.position = (Vector2){WIDTH-20,(HEIGHT-new_paddle.size.y)/2.0 };
    new_paddle.speed = 100;
    return new_paddle;
};

int main() {
    InitWindow(WIDTH, HEIGHT, "Pong Game");
    Paddle player = PADDLE_new((Vector2){10,60});

    float movement_dir = 0;

    while (!WindowShouldClose()) {
        float dt = GetFrameTime();

        // read inputs
        if (IsKeyDown(KEY_S)) movement_dir = 1;
        else if (IsKeyDown(KEY_W)) movement_dir = -1;
        else movement_dir =0;

        player.position.y += movement_dir * player.speed * dt ;

        BeginDrawing();
            DrawFPS(0, 0);
            ClearBackground(BgColor);
            PADDLE_draw(&player);
        EndDrawing();
    }
    return 0;
}

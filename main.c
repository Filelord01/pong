#include "raylib.h"
#include "stdio.h"

const int WIDTH = 800;
const int HEIGHT = 450;

const Vector2 PaddleBaseSize = (Vector2){10,60};

Color BgColor = (Color){0,0,0};

typedef struct{
    Vector2 position;
    Vector2 size;
    float speed;
}Paddle;

void PADDLE_draw(Paddle *paddle) {
    DrawRectangleV(paddle->position, paddle->size, WHITE);
};

Paddle PADDLE_new(Vector2 start_position){
    Paddle new_paddle;
    new_paddle.size = PaddleBaseSize;
    new_paddle.position = start_position ;
    new_paddle.speed = 100;
    return new_paddle;
};

int main() {
    InitWindow(WIDTH, HEIGHT, "Pong Game");
    Paddle player1 = PADDLE_new((Vector2){WIDTH-20,(HEIGHT-PaddleBaseSize.y)/2.0 });
    Paddle player2 = PADDLE_new((Vector2){20,(HEIGHT-PaddleBaseSize.y)/2.0});

    float p1_dir = 0;
    float p2_dir = 0;

    while (!WindowShouldClose()) {
        float dt = GetFrameTime();

        // read inputs
        if (IsKeyDown(KEY_DOWN)) p1_dir = 1;
        else if (IsKeyDown(KEY_UP)) p1_dir = -1;
        else p1_dir =0;
        player1.position.y += p1_dir * player1.speed * dt ;

        if (IsKeyDown(KEY_S)) p2_dir = 1;
        else if (IsKeyDown(KEY_W)) p2_dir = -1;
        else p2_dir =0;
        player2.position.y += p2_dir * player2.speed * dt ;

        BeginDrawing();
            DrawFPS(0, 0);
            ClearBackground(BgColor);
            PADDLE_draw(&player1);
            PADDLE_draw(&player2);
        EndDrawing();
    }
    return 0;
}

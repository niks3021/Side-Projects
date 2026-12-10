#if __has_include(<raylib.h>)
#include <raylib.h>
#elif __has_include(</opt/homebrew/include/raylib.h>)
#include </opt/homebrew/include/raylib.h>
#elif __has_include(</usr/local/include/raylib.h>)
#include </usr/local/include/raylib.h>
#else
#error "raylib.h not found; install raylib or add its include directory to your compiler include path"
#endif
//compile using build.bash
int main() {
    InitWindow(800, 450, "raylib C++ Window");
    SetTargetFPS(60);

    while (!WindowShouldClose()) {
        BeginDrawing();
            ClearBackground(RAYWHITE);
            DrawText("Congrats! You created your first window!", 190, 200, 20, LIGHTGRAY);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}

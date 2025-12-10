#include "raylib.h"
#include "game.h"
using namespace std;

double lastUpdateTime = 0;

bool EventTriggered(double interval)
{
    double currentTime = GetTime();
    if(currentTime - lastUpdateTime >= interval)
    {
        lastUpdateTime = currentTime;
        return true;
    }
    return false;
}

int main() {
    
    InitWindow(500,620, "tetoris");
    SetTargetFPS(60);

    Game game = Game();

    

     while (WindowShouldClose() == false)
    {
        game.HandleInput();
        if(EventTriggered(0.2))
        {
            game.MoveBlockDown();
        }
        BeginDrawing();
        ClearBackground(WHITE);
        game.Draw();
        EndDrawing();
    }
    
    CloseWindow();
    return 0;
}
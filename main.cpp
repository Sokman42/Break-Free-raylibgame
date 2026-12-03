#include "raylib.h"

/*
PROG33921 - Game Engineering Principles
Professor: Yan Cui 

Game Project Program
By Group 4:
- Austin Sinclair
- Harpuneet Kaur
Student #: 991 796 841

Game Title: Break-Free
- Raylib Escape Room Game - Point and Click

*/

// Define constants for later use
#define MAX_TRAIL_LENGTH 30

// Defining necessary classes
//------------------------------------------------------------------------------------
//Inventory class uses booleans to determine if items have been obtained
class Inventory {
    public:
    bool hasPole = false;
    bool hasBulb = false;
    bool hasFuse = false;
    bool hasKey = false;
};

//Enum for screen handling
typedef enum GameScreen { LOGO = 0, TITLE, GAMEPLAY, GOODENDING, BADENDING} GameScreen;

//------------------------------------------------------------------------------------
// Program main entry point
//------------------------------------------------------------------------------------
int main(void)
{
    // Initialization
    //--------------------------------------------------------------------------------------
    const int screenWidth = 800;
    const int screenHeight = 600;

    InitWindow(screenWidth, screenHeight, "Break-Free - Point-and-Click Escape");

    //Loading images:
    //TODO get images loaded and drawn on the screen
    Image pole = LoadImage("assets/img/pole.png");
    Image fuse = LoadImage("assets/img/fuse.png");
    Image key = LoadImage("assets/img/key.png");
    Image bulb = LoadImage("assets/img/bulb.png");

    //start on logo load screen
    GameScreen currentScreen = LOGO;

    int framesCounter = 0;

    SetTargetFPS(60);
    //--------------------------------------------------------------------------------------

    // Main game loop
    while (!WindowShouldClose())    // Detect window close button or ESC key
    {
        // Update
        //----------------------------------------------------------------------------------

        Vector2 mousePosition = GetMousePosition();


        //Handle multiple screens
        switch (currentScreen)
        {
            //Load logo screen, use frames to count seconds for transition to title page
            case LOGO:
            {
                framesCounter++;
                if (framesCounter > 10) {
                    currentScreen = TITLE;
                }
            } break;

            //Load title screen, display title, instructions, and premise
            case TITLE:
            {

                if (IsKeyPressed(KEY_ENTER) || IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
                    currentScreen = GAMEPLAY;
                }
            } break;

            //Load gameplay screen. Handle timer, and all game logic
            case GAMEPLAY:
            {

                //Determine if time ran out or if user opens door, decide on ending screen
                if (IsKeyPressed(KEY_ENTER) || IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
                    currentScreen = GOODENDING;
                }
            } break;

            //Load good ending if player opens the door in time
            case GOODENDING:
            {

                if( IsKeyPressed(KEY_ENTER) || IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
                    currentScreen = TITLE;
                }
            } break;
            //Load bad ending screen if player runs out of time
            case BADENDING:
            {

                if( IsKeyPressed(KEY_ENTER) || IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
                    currentScreen = TITLE;
                }
            } break;
            default: break;
        }

        //----------------------------------------------------------------------------------

        // Draw
        //----------------------------------------------------------------------------------
        BeginDrawing();

            ClearBackground(GOLD);

            //Handle different drawings based on current screen
            switch(currentScreen) {

                //Quickly displays company and logo, loads into title
                case LOGO:
                {
                    DrawText("A game by - Puzzle Maniacs", 125, 200, 40, DARKGRAY);
                    DrawText("Loading...", 350, 300, 20, DARKGRAY);
                } break;

                //Title screen shows game name, instructions, and how to begin playing
                case TITLE:
                {
                    DrawRectangle(0, 0, screenWidth, screenHeight, MAROON);
                    DrawRectangle(90, 290, 615, 150, DARKBROWN);
                    DrawText("Break-Free", 225, 100, 60, WHITE);
                    DrawText("Instructions: ", 325, 300, 20, LIME);
                    DrawText("- You are trapped in a room! Find a key to open the door and escape!", 100, 330, 18, LIME);
                    DrawText("- use the mouse to click - interact with objects in the room!", 100, 350, 18, LIME);
                    DrawText("- click to drag items from your inventory", 100, 370, 18, LIME);
                    DrawText("- while holding an item, let go over an object to use the item.", 100, 390, 18, LIME);
                    DrawText("- press the 'H' key for hints - escape before the timer runs out!", 100, 410, 18, LIME);

                    //TESTING - TODO: implement images for inventory and drag them onto an object 
                    // ImageDrawImage(&pole, );

                    DrawText("Left-Click or Press Enter to Start the Game!", 50, screenHeight - 125, 30, LIGHTGRAY);
                } break;

                //Main gameplay screen, all game assets will be drawn here
                case GAMEPLAY:
                {
                    //Drawing game assets

                    //test circle for clicking
                    DrawCircle(200,200, 10.0f, GRAY);


                }
            }

            


            // Draw a distinct white circle for the current mouse location
            DrawCircleV(mousePosition, 5.0f, WHITE);

            

        EndDrawing();
        //----------------------------------------------------------------------------------
    }

    // De-Initialization
    //--------------------------------------------------------------------------------------
    CloseWindow();         // Close window and OpenGL context
    //--------------------------------------------------------------------------------------

    return 0;
}
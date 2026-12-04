#include "raylib.h"

/*
PROG33921 - Game Engineering Principles
Professor: Yan Cui 

Game Project Program
By Group 4:
- Austin Sinclair (991 796 841)
- Harpuneet Kaur (991 627 441)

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

    SetConfigFlags(FLAG_VSYNC_HINT | FLAG_MSAA_4X_HINT | FLAG_WINDOW_HIGHDPI);
    InitWindow(screenWidth, screenHeight, "Break-Free - Point-and-Click Escape");

    //Loading images:
    //TODO get images loaded and drawn on the screen
    Image pole = LoadImage("assets/imgs/pole.png");
    Image fuse = LoadImage("assets/imgs/fuse.png");
    Image key = LoadImage("assets/imgs/key.png");
    Image bulb = LoadImage("assets/imgs/bulb.png");

    //Room images - using texture because we eventually load to texture from image to draw
    //tried to make this simpler for myself - can be changed if needed
    Texture2D texRoom = LoadTexture("assets/imgs/room.png");
    Texture2D texCarpet = LoadTexture("assets/imgs/carpet.png");
    Texture2D texCarpetUp = LoadTexture("assets/imgs/carpet2.png");
    Texture2D texDoor = LoadTexture("assets/imgs/door.png");
    Texture2D texSafe = LoadTexture("assets/imgs/locker.png");
    Texture2D texElectricalBox = LoadTexture("assets/imgs/electrical.png");
    Texture2D texLightFixture = LoadTexture("assets/imgs/fixture.png");
    //Texture2D texCeilingScratch = LoadTexture("assets/imgs/ceiling.png");

    //rectangle placements
    //Rectangle ceilingRec = {475.0f, 28.0f, 85.0f, 34.0f};
    Rectangle carpetRec = {0.0f, 420.0f, 800.0f, 180.0f};
    Rectangle electricalRec = {185.0f, 232.0f, 82.0f, 102.0f};
    Rectangle doorRec = {345.0f, 235.0f, 110.0f, 210.0f};
    Rectangle fixtureRec = {370.0f, 116.0f, 50.0f, 65.0f};
    Rectangle lockerRec = {500.0f, 232.0f, 82.0f, 102.0f};
    Rectangle wallTextRec = {460.0f, 350.0f, 120.0f, 40.0f};

    //to test displaying code when bulb's on
    bool bulbOn = false;

    //to test changing carpet image when carpet clicked
    bool carpetTouched = false;

    //tracks whether player has unlocked/opened the exit door
    bool doorOpened = false;

    //5-minute escape timer in seconds
    const float startTimeSeconds = 20.0f;
    float timeRemaining = startTimeSeconds; 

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
                //mouse click for carpet
                if (!carpetTouched && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
                    if (CheckCollisionPointRec(mousePosition, carpetRec)) {
                        carpetTouched = true;

                        //logic for adding pole to inventory or making pole visible
                    }
                }

                //Determine if time ran out or if user opens door, decide on ending screen
                //if (IsKeyPressed(KEY_ENTER) || IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
                //    currentScreen = GOODENDING;
                //}

                //player fails to escape
                if(!doorOpened){
                    //game timer
                    timeRemaining -= GetFrameTime();

                    if(timeRemaining <= 0.0f) {
                        timeRemaining = 0.0f;
                        currentScreen = BADENDING;
                        break;
                    }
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
                    ClearBackground(BLACK);

                    //change room color with bulbOn
                    Color roomTint = bulbOn ? WHITE : GRAY;

                    //carpet image
                    Texture2D activeCarpet = carpetTouched ? texCarpetUp : texCarpet;

                    if (texRoom.id > 0) 
                        DrawTexturePro(texRoom, {0.0f, 0.0f, (float)texRoom.width, (float)texRoom.height}, {0.0f, 0.0f, (float)screenWidth, (float)screenHeight}, {0.0f, 0.0f}, 0.0f, roomTint);
                    if (activeCarpet.id > 0) 
                        DrawTexturePro(activeCarpet, {0.0f, 0.0f, (float)activeCarpet.width, (float)activeCarpet.height}, carpetRec, {0.0f, 0.0f}, 0.0f, roomTint);
                    //if (texCeilingScratch.id > 0) 
                    //    DrawTexturePro(texCeilingScratch, {0.0f, 0.0f, (float)texCeilingScratch.width, (float)texCeilingScratch.height}, ceilingRec, {0.0f, 0.0f}, 0.0f, roomTint);
                    if (texSafe.id > 0) 
                        DrawTexturePro(texSafe, {0.0f, 0.0f, (float)texSafe.width, (float)texSafe.height}, lockerRec, {0.0f, 0.0f}, 0.0f, roomTint);
                    if (texElectricalBox.id > 0) 
                        DrawTexturePro(texElectricalBox, {0.0f, 0.0f, (float)texElectricalBox.width, (float)texElectricalBox.height}, electricalRec, {0.0f, 0.0f}, 0.0f, roomTint);
                    if (texLightFixture.id > 0) 
                        DrawTexturePro(texLightFixture, {0.0f, 0.0f, (float)texLightFixture.width, (float)texLightFixture.height}, fixtureRec, {0.0f, 0.0f}, 0.0f, roomTint);
                    if (texDoor.id > 0) 
                        DrawTexturePro(texDoor, {0.0f, 0.0f, (float)texDoor.width, (float)texDoor.height}, doorRec, {0.0f, 0.0f}, 0.0f, roomTint);

                    //draw scratches on ceiling
                    Color scratchColor = Fade(DARKGRAY, bulbOn ? 0.65f : 0.55f);
                    if (roomTint.r < 255) //dimmed state when bulbOff
                    {
                        scratchColor = Fade(BLACK, 0.55f);
                    }

                    DrawLineEx({488.0f, 36.0f}, {514.0f, 46.0f}, 1.5f, scratchColor);
                    DrawLineEx({494.0f, 50.0f}, {522.0f, 35.0f}, 1.5f, scratchColor);
                    DrawLineEx({518.0f, 42.0f}, {546.0f, 53.0f}, 1.5f, scratchColor);
                    DrawLineEx({526.0f, 54.0f}, {548.0f, 39.0f}, 1.5f, scratchColor);
                    
                    //text on wall only appears when bulb turns on
                    if (bulbOn)
                    {
                        DrawText("CODE: 1345", (int)wallTextRec.x + 6, (int)wallTextRec.y + 18, 22, BLACK);
                    }

                    //test circle for clicking
                    DrawCircle(200,200, 10.0f, GRAY);

                    //Timer
                    int totalSeconds = (int)timeRemaining;
                    int minutes = totalSeconds / 60;
                    int seconds = totalSeconds % 60;
                    Color timerColor = (timeRemaining <= 15.0f) ? RED : RAYWHITE;

                    DrawText(TextFormat("TIME LEFT: %02d:%02d", minutes, seconds), screenWidth - 210, 18, 22, timerColor);

                } break;

                //Bad ending screen - player didn't escape
                case BADENDING:
                {
                    if(timeRemaining <= 0.0f && !doorOpened) {
                        DrawRectangle(0, 0, screenWidth, screenHeight, BLACK);
                        DrawText("TIME'S UP", 95, 160, 38, RED);
                        DrawText("The clock hit zero before you could open the door.", 95, 225, 22, LIGHTGRAY);
                        DrawText("Left-Click or Press Enter to Try Again", 95, 260, 22, LIGHTGRAY);
                    }
                }
            }

            // Draw a distinct white circle for the current mouse location
            DrawCircleV(mousePosition, 5.0f, WHITE);

            

        EndDrawing();
        //----------------------------------------------------------------------------------
    }

    // De-Initialization
    //--------------------------------------------------------------------------------------
    //Unload textures
    UnloadTexture(texRoom);
    UnloadTexture(texCarpet);
    UnloadTexture(texCarpetUp);
    UnloadTexture(texDoor);
    UnloadTexture(texSafe);
    UnloadTexture(texElectricalBox);
    UnloadTexture(texLightFixture);
    //UnloadTexture(texCeilingScratch);

    //Unload images
    UnloadImage(pole);
    UnloadImage(fuse);
    UnloadImage(key);
    UnloadImage(bulb);

    CloseWindow();         // Close window and OpenGL context
    //--------------------------------------------------------------------------------------

    return 0;
}
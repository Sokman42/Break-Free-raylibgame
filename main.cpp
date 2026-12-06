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
typedef enum GameScreen { LOGO = 0, TITLE, GAMEPLAY, FUSERIDDLE, SAFECODE, GOODENDING, BADENDING} GameScreen;

//Enum for dragging inventory items
enum SelectedItem { NONE = 0, POLE, BULB, FUSE, KEY };

//Hint System
const char* getNextHint(
    const Inventory& inv, 
    bool carpetTouched, 
    bool bulbInstalled,
    bool bulbOn,
    int& hintToggle) 
{

    //Stage 1: No pole and carpet not checked yet
    if (!inv.hasPole && !carpetTouched) {
        if (hintToggle == 0) {
            hintToggle = 1;
            return "Try and see if you can find a pole.";
        }

        hintToggle = 0;
        return "Try looking under the carpet.";
    }

    //Stage 2: Has pole, still needs bulb and fuse
    if (inv.hasPole && !inv.hasBulb && !bulbInstalled) {
        return "Reach up toward those scratches on the ceiling.";
    }

    //Stage 3: has bulb but isn't installed it yet
    if (inv.hasBulb && !bulbInstalled) {
        return "Try putting the bulb in the light fixture.";
    }

    //Stage 4: bulb is installed still needs power
    if (bulbInstalled && !bulbOn && inv.hasFuse) { 
        return "Use the fuse and electrical box to get power flowing";
    }

    //Stage 5: light is on and code appears but safe not opened
    if (bulbOn && !inv.hasKey) {
        return "What could the numbers be used for? Maybe the safe?";
    }

    //Stage 6: has key, ready to unlock door
    if (inv.hasKey) {
        return "You've got the key - time to open the door.";
    }

    return "Check what you haven't interacted with yet.";
};

//verify riddle answer
bool isCorrectRiddleAnswer(const char input[]) {
    return input[0] == 'l' &&
           input[1] == 'i' &&
           input[2] == 'g' &&
           input[3] == 'h' &&
           input[4] == 't' &&
           input[5] == '\0';
}

//verify safe code
bool isCorrectSafeCode(const char input[]) {
    return input[0] == '1' &&
           input[1] == '3' &&
           input[2] == '7' &&
           input[3] == '5' &&
           input[4] == '\0';
}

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
    //Inventory images:
    Texture2D texPole = LoadTexture("assets/imgs/pole.png");
    Texture2D texBulb = LoadTexture("assets/imgs/bulb.png");
    Texture2D texFuse = LoadTexture("assets/imgs/fuse.png");
    Texture2D texKey = LoadTexture("assets/imgs/key.png");

    //Room images - using texture 
    Texture2D texRoom = LoadTexture("assets/imgs/room.png");
    Texture2D texCarpet = LoadTexture("assets/imgs/carpet.png");
    Texture2D texCarpetUp = LoadTexture("assets/imgs/carpet2.png");
    Texture2D texDoor = LoadTexture("assets/imgs/door.png");
    Texture2D texSafe = LoadTexture("assets/imgs/locker.png");
    Texture2D texElectricalBox = LoadTexture("assets/imgs/electrical.png");
    Texture2D texLightFixture = LoadTexture("assets/imgs/fixture.png");

    //Image for Good End - using Texture
    Texture2D texGoodEnd = LoadTexture("assets/imgs/goodend.png");
    //Convert texture to rectangle for placement
    Rectangle goodEndRec = {0.0f, 0.0f, 800.0f, 600.0f};

    //rectangle placements
    Rectangle carpetRec = {0.0f, 420.0f, 800.0f, 180.0f};
    Rectangle electricalRec = {185.0f, 232.0f, 82.0f, 102.0f};
    Rectangle doorRec = {345.0f, 235.0f, 110.0f, 210.0f};
    Rectangle fixtureRec = {370.0f, 116.0f, 50.0f, 65.0f};
    Rectangle lockerRec = {500.0f, 232.0f, 82.0f, 102.0f};
    Rectangle wallTextRec = {460.0f, 350.0f, 120.0f, 40.0f};
    Rectangle ceilingRec = {475.0f, 28.0f, 90.0f, 40.0f};
    //Used for finding pole, not just displaying
    Rectangle clickableCarpetRec = {100.0f, 460.0f, 600.0f, 125.0f };

    //rectangle inventory placements
    Rectangle poleRec = {35.0f, 235.0f, 70.0f, 70.0f};
    Rectangle bulbRec = {35.0f, 327.0f, 70.0f, 70.0f};
    Rectangle fuseRec = {35.0f, 419.0f, 70.0f, 70.0f};
    Rectangle keyRec  = {35.0f, 143.0f, 70.0f, 70.0f};

    //Fuse riddle & input
    Rectangle riddleInputRec = {230.0f, 295.0f, 340.0f, 42.0f};
    bool riddleWrongFeedback = false;
    char riddleInput[32] = "";
    int riddleLetterCount = 0;
    bool showRiddleHint = false;

    //Safe code & input
    Rectangle safeInputRec = {230.0f, 295.0f, 340.0f, 42.0f};
    bool safeWrongFeedback = false;
    char safeInput[16] = "";
    int safeLetterCount = 0;
    bool safeUnlocked = false;
    bool showSafeHint = false;
    const char* screenHintText = "";

    //Game logic initialize
    Inventory* inv = new Inventory();
    SelectedItem selectedItem = NONE;
    bool showDialog = false;
    const char* dialogText = "";

    bool powerOn = false;
    bool bulbInstalled = false;
    bool carpetTouched = false; //user touched carpet
    bool bulbOn = false;

    //Victory boolean
    bool escaped = false;

    int hintToggle = 0; //for hints

    //5-minute escape timer in seconds
    const float startTimeSeconds = 300.0f;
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

        //game timer
        //Also handles Bad Ending Screen Switching
        if(!escaped && (currentScreen == GAMEPLAY || currentScreen == FUSERIDDLE || currentScreen == SAFECODE)){
            timeRemaining -= GetFrameTime();

            if(timeRemaining <= 0.0f) {
                timeRemaining = 0.0f;
                currentScreen = BADENDING;  //if user fails to open door
                break;
            }
        }

        //Handle multiple screens
        switch (currentScreen)
        {
            //Load logo screen, use frames to count seconds for transition to title page
            case LOGO:
            {
                framesCounter++;
                if (framesCounter > 120) {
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

                //mouse click for carpetClick handling logic. Show sepcific dialog when clicking on specific items
                //Ensure left clicks close dialog before interacting with other items
                if(showDialog) {
                    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
                        showDialog = false;
                    }
                }
                else {
                    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
                        //CLICK CARPET
                        if (!carpetTouched) {
                            if (CheckCollisionPointRec(mousePosition, clickableCarpetRec)) {
                                carpetTouched = true;
                                dialogText = "You lift the carpet and find a long pole. Could be useful.";
                                showDialog = true;

                                //logic for adding pole to inventory or making pole visible
                                inv->hasPole = true;
                            }
                        }
                        //CLICK ELECTRICAL BOX
                        if (CheckCollisionPointRec(mousePosition, electricalRec)) {
                            if (powerOn) {
                                dialogText = "The fuse is in place and power is humming.";
                            }
                            else {
                                dialogText = "The electrical box seems to be missing a fuse...";
                            }
                            showDialog = true;
                        }
                        //CLICK DOOR
                        if (CheckCollisionPointRec(mousePosition, doorRec)) {
                            dialogText = "The door is locked... I need a key to escape!",
                            showDialog = true;
                        }
                        //CLICK LIGHT FIXTURE
                        //Different conditions for state of room power and bulb installation
                        if (CheckCollisionPointRec(mousePosition, fixtureRec)) {
                            if(bulbInstalled && !powerOn) {
                                dialogText = "The bulb is in correctly, but there is no power...",
                                showDialog = true;
                            }
                            else if(!bulbInstalled && !powerOn) {
                                dialogText = "An empty light fixture. If only I had a spare bulb...",
                                showDialog = true;
                            }
                            else if(!bulbInstalled && powerOn) {
                                dialogText = "Looks like it's getting power, but it needs a bulb.",
                                showDialog = true;
                            }
                            //both bulb and power are working
                            else {
                                dialogText = "The light is on! I think I can see better now.",
                                showDialog = true;
                            }
                        }
                        //CLICK SAFE
                        //Testing to turn power on and off
                        if (CheckCollisionPointRec(mousePosition, lockerRec)) {
                            if (safeUnlocked) {
                                dialogText = "The safe is already open.";
                                showDialog = true;
                            }
                            else if (!powerOn) {
                                dialogText = "A safe. Something valuable must be inside. ",
                                showDialog = true;
                            }
                            else {
                                safeWrongFeedback = false;
                                safeInput[0] = '\0';
                                safeLetterCount = 0;
                                selectedItem = NONE;
                                currentScreen = SAFECODE;
                            }
                            
                        }
                        //CLICK CEILING
                        if (CheckCollisionPointRec(mousePosition, ceilingRec)) {
                            if (inv->hasBulb || powerOn || bulbInstalled) {
                                dialogText = "I don't think there's anything else up there.";
                                showDialog = true;
                            } else {
                                dialogText = "The ceiling looks worn. I need something long to reach it.";
                            showDialog = true;
                            }
                            
                        }

                        //Click handling for INVENTORY ITEMS
                        if (inv->hasPole && CheckCollisionPointRec(mousePosition, poleRec)) {
                            selectedItem = POLE;
                        }
                        if (inv->hasBulb && CheckCollisionPointRec(mousePosition, bulbRec)) {
                            selectedItem = BULB;
                        }
                        if (inv->hasFuse && CheckCollisionPointRec(mousePosition, fuseRec)) {
                            selectedItem = FUSE;
                        }
                        if (inv->hasKey && CheckCollisionPointRec(mousePosition, keyRec)) {
                            selectedItem = KEY;
                        }
                        

                        //USING ITEMS
                        //With pole selected
                        //Using pole on ceiling marks. Gain lightbulb, discard pole
                        if (selectedItem == POLE) {
                            if (CheckCollisionPointRec(mousePosition, ceilingRec)) {
                                dialogText = "I hit the ceiling with the pole. A lightbulb and fuse fall out!";
                                showDialog = true;
                                inv->hasBulb = true;
                                inv->hasPole = false;
                                inv->hasFuse = true;

                                selectedItem = NONE;
                            }
                        }

                        //With Bulb Selected
                        //Using bulb on light fixture installs the bulb, discard bulb
                        if (selectedItem == BULB) {
                            if (CheckCollisionPointRec(mousePosition, fixtureRec)) {
                                dialogText = "I installed the light bulb.";
                                showDialog = true;
                                inv->hasBulb = false;
                                bulbInstalled = true;

                                selectedItem = NONE;
                            }
                        }
 
                        //With Fuse selected
                        //Using fuse on electrical box restores power, discard fuse
                        if (selectedItem == FUSE) {
                            if (CheckCollisionPointRec(mousePosition, electricalRec)) {
                                riddleWrongFeedback = false;
                                riddleInput[0] = '\0';
                                riddleLetterCount = 0;

                                selectedItem = NONE;
                                currentScreen = FUSERIDDLE;
                            }
                        }


                        //With Key selected
                        //Using key on door unlocks the room - Player Breaks Free!
                        if (selectedItem == KEY) {
                            if (CheckCollisionPointRec(mousePosition, doorRec)) {
                                dialogText = "The key unlocked the door! I can finally escape!";
                                showDialog = true;
                                //Clearing inventory
                                inv->hasKey = false;
                                selectedItem = NONE;
                                escaped = true;
                            }
                        }
                    }
                }
                

                //Unselecting item
                if (IsMouseButtonPressed(MOUSE_BUTTON_RIGHT)) {
                    selectedItem = NONE;
                }
                if (bulbInstalled && powerOn) {
                    bulbOn = true;
                } else {
                    bulbOn = false;
                }
                
                //cycle to next hint when pressing TAB
                if (IsKeyPressed(KEY_TAB)) {
                    dialogText = getNextHint(*inv, carpetTouched, bulbInstalled, bulbOn, hintToggle);
                    showDialog = true;
                }

                //Navigate to Good Ending if player successfully opens door
                if (escaped) {
                    currentScreen = GOODENDING;
                }
            } break;

            //Riddle screen when player drags the fuse over to electrical socket
            case FUSERIDDLE:
            {
                
                if (IsMouseButtonPressed(MOUSE_BUTTON_RIGHT)) {
                    riddleWrongFeedback = false;
                    showRiddleHint = false;
                    riddleInput[0] = '\0';
                    riddleLetterCount = 0;
                    currentScreen = GAMEPLAY;
                    break;
                }

                if (showRiddleHint && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
                    showRiddleHint = false;
                }
                else {
                    int key = GetCharPressed();
                    while (key > 0) {
                        if (key >= 'A' && key <= 'Z') {
                            key = key + ('a' - 'A');
                        }

                        if ((key >= 32) && (key <= 125) && (riddleLetterCount < 20)) {
                            riddleInput[riddleLetterCount] = (char)key;
                            riddleInput[riddleLetterCount + 1] = '\0';
                            riddleLetterCount++;
                            riddleWrongFeedback = false;
                        }

                        key = GetCharPressed();
                    }

                    if (IsKeyPressed(KEY_BACKSPACE) && riddleLetterCount > 0) {
                        riddleLetterCount--;
                        riddleInput[riddleLetterCount] = '\0';
                        riddleWrongFeedback = false;
                    }

                    if (IsKeyPressed(KEY_ENTER)) {
                        if (isCorrectRiddleAnswer(riddleInput)) {
                            riddleWrongFeedback = false;
                            riddleInput[0] = '\0';
                            riddleLetterCount = 0;

                            inv->hasFuse = false;
                            powerOn = true;
                            bulbOn = (bulbInstalled && powerOn);
                            dialogText = "You installed the fuse and restored power!";
                            showDialog = true;
                            currentScreen = GAMEPLAY;
                        }
                        else {
                            riddleWrongFeedback = true;
                        }
                    }

                    if(IsKeyPressed(KEY_TAB)) {
                        screenHintText = "The answer is light.";
                        showRiddleHint = true;
                    }
                }   
            } break;

            case SAFECODE:
            {
                if (IsMouseButtonPressed(MOUSE_BUTTON_RIGHT)) {
                    safeWrongFeedback = false;
                    showSafeHint = false;
                    safeInput[0] = '\0';
                    safeLetterCount = 0;
                    currentScreen = GAMEPLAY;
                    break;
                }

                if (showSafeHint && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
                    showSafeHint = false;
                }
                else {
                    int key = GetCharPressed();
                    while (key > 0) {
                        if (key >= 'A' && key <= 'Z') {
                            key = key + ('a' - 'A');
                        }

                        if ((key >= '0') && (key <= '9') && (safeLetterCount < 8)) {
                            safeInput[safeLetterCount] = (char)key;
                            safeInput[safeLetterCount + 1] = '\0';
                            safeLetterCount++;
                            safeWrongFeedback = false;
                        }

                        key = GetCharPressed();
                    }

                    if (IsKeyPressed(KEY_BACKSPACE) && safeLetterCount > 0) {
                        safeLetterCount--;
                        safeInput[safeLetterCount] = '\0';
                        safeWrongFeedback = false;
                    }

                    if (IsKeyPressed(KEY_ENTER)) {
                        if (isCorrectSafeCode(safeInput)) {
                            safeWrongFeedback = false;
                            safeInput[0] = '\0';
                            safeLetterCount = 0;
                            safeUnlocked = true;

                            inv->hasKey = true;
                            dialogText = "The safe is open and you found a key!";
                            showDialog = true;
                            currentScreen = GAMEPLAY;
                        }
                        else {
                            safeWrongFeedback = true;
                        }
                    }

                    //hint
                    if(IsKeyPressed(KEY_H)) {
                        screenHintText = "Colored digits should be in the order of colors.";
                        showSafeHint = true;
                    }

                }
            } break;

            //Load good ending if player opens the door in time
            case GOODENDING:
            {
                if( IsKeyPressed(KEY_ENTER) || IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
                    //return to title
                    currentScreen = TITLE;
                    //reset timer and other game-states
                    timeRemaining = startTimeSeconds;
                    powerOn = false;
                    bulbInstalled = false;
                    selectedItem = NONE;
                    carpetTouched = false;
                    escaped = false;
                    dialogText = "";
                    showDialog = false;
                    hintToggle = 0;
                    riddleWrongFeedback = false;
                    riddleInput[0] = '\0';
                    riddleLetterCount = 0;
                    safeWrongFeedback = false;
                    safeInput[0] = '\0';
                    safeLetterCount = 0;
                    safeUnlocked = false;
                    showRiddleHint = false;
                    showSafeHint = false;
                    screenHintText = "";
                    //reset full inventory in-case items were unused
                    inv->hasPole = false;
                    inv->hasBulb = false;
                    inv->hasFuse = false;
                    inv->hasKey = false;
                }
            } break;
            //Load bad ending screen if player runs out of time
            case BADENDING:
            {
                if( IsKeyPressed(KEY_ENTER) || IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
                    //return to title
                    currentScreen = TITLE;
                    //reset timer and other game-states
                    timeRemaining = startTimeSeconds;
                    powerOn = false;
                    bulbInstalled = false;
                    selectedItem = NONE;
                    carpetTouched = false;
                    escaped = false;
                    dialogText = "";
                    showDialog = false;
                    hintToggle = 0;
                    riddleWrongFeedback = false;
                    riddleInput[0] = '\0';
                    riddleLetterCount = 0;
                    safeWrongFeedback = false;
                    safeInput[0] = '\0';
                    safeLetterCount = 0;
                    safeUnlocked = false;
                    showRiddleHint = false;
                    showSafeHint = false;
                    screenHintText = "";
                    //reset full inventory in-case items were unused
                    inv->hasPole = false;
                    inv->hasBulb = false;
                    inv->hasFuse = false;
                    inv->hasKey = false;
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
                    DrawRectangle(90, 290, 615, 170, DARKBROWN);
                    DrawText("Break-Free", 225, 100, 60, WHITE);
                    DrawText("Instructions: ", 325, 300, 20, LIME);
                    DrawText("- You are trapped in a room! Find a key to open the door and escape!", 100, 330, 18, LIME);
                    DrawText("- left click mouse to interact with objects in the room", 100, 350, 18, LIME);
                    DrawText("- left click to hold an item and drag it with the mouse", 100, 370, 18, LIME);
                    DrawText("- left click while holding an item to try using it on an object", 100, 390, 18, LIME);
                    DrawText("- right click while holding an item to put it down", 100, 410, 18, LIME);
                    DrawText("- press the 'TAB' key for hints - escape before the timer runs out!", 100, 430, 18, LIME);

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

                    //Drawing Inventory Bar
                    DrawRectangle(20, 100, 100, 400, RAYWHITE);
                    DrawRectangle(26, 106, 88, 388, LIGHTGRAY);
                    DrawText("Inventory", 30, 110, 16, BLACK);
                    DrawLineEx({20.0f, 132.0f}, {120.0f, 132.0f}, 2.0f, BLACK);
                    DrawLineEx({20.0f, 224.0f}, {120.0f, 224.0f}, 3.0f, RAYWHITE);
                    DrawLineEx({20.0f, 316.0f}, {120.0f, 316.0f}, 3.0f, RAYWHITE);
                    DrawLineEx({20.0f, 408.0f}, {120.0f, 408.0f}, 3.0f, RAYWHITE);

                    if(inv->hasPole) {
                        DrawTexturePro(texPole, {0.0f, 0.0f, (float)texPole.width, (float)texPole.height}, poleRec, {0.0f, 0.0f}, 0.0f, WHITE);
                    }
                    if(inv->hasBulb) {
                        DrawTexturePro(texBulb, {0.0f, 0.0f, (float)texBulb.width, (float)texBulb.height}, bulbRec, {0.0f, 0.0f}, 0.0f, WHITE);
                    }
                    if(inv->hasFuse) {
                        DrawTexturePro(texFuse, {0.0f, 0.0f, (float)texFuse.width, (float)texFuse.height}, fuseRec, {0.0f, 0.0f}, 0.0f, WHITE);
                    }
                    if(inv->hasKey) {
                        DrawTexturePro(texKey, {0.0f, 0.0f, (float)texKey.width, (float)texKey.height}, keyRec, {0.0f, 0.0f}, 0.0f, WHITE);
                    }

                    //Handle drawing draggable inventory items
                    if (selectedItem == POLE) {
                        Rectangle draggable = {mousePosition.x -35, mousePosition.y - 35, 70, 70};

                        DrawTexturePro(texPole, {0.0f, 0.0f, (float)texPole.width, (float)texPole.height}, draggable, {0.0f, 0.0f}, 0, WHITE);
                    }
                    //Handle drawing draggable inventory items
                    if (selectedItem == BULB) {
                        Rectangle draggable = {mousePosition.x -35, mousePosition.y - 35, 70, 70};

                        DrawTexturePro(texBulb, {0.0f, 0.0f, (float)texBulb.width, (float)texBulb.height}, draggable, {0.0f, 0.0f}, 0, WHITE);
                    }
                    //Handle drawing draggable inventory items
                    if (selectedItem == FUSE) {
                        Rectangle draggable = {mousePosition.x -35, mousePosition.y - 35, 70, 70};

                        DrawTexturePro(texFuse, {0.0f, 0.0f, (float)texFuse.width, (float)texFuse.height}, draggable, {0.0f, 0.0f}, 0, WHITE);
                    }
                    //Handle drawing draggable inventory items
                    if (selectedItem == KEY) {
                        Rectangle draggable = {mousePosition.x -35, mousePosition.y - 35, 70, 70};

                        DrawTexturePro(texKey, {0.0f, 0.0f, (float)texKey.width, (float)texKey.height}, draggable, {0.0f, 0.0f}, 0, WHITE);
                    }

                    
                    //text on wall only appears when bulb turns on
                    if (bulbOn)
                    {
                        DrawText("1", 155, 165, 24, MAROON);
                        DrawText("3", 635, 120, 24, BLUE);
                        DrawText("7", 295, 385, 24, DARKGREEN);
                        DrawText("5", 645, 365, 24, DARKBROWN);
                    }


                    //Handle drawing dialog box
                    if (showDialog) {
                        DrawRectangle(120, 470, 650, 100, Fade(DARKGRAY, 0.8f));
                        DrawRectangleLinesEx({120, 470, 650, 100}, 3.0f, WHITE);
                        DrawText(dialogText, 140, 500, 20, WHITE);
                        DrawText("Left-Click to continue", 560, 540, 12, LIGHTGRAY);
                    }                    
                    
                    //Timer
                    int totalSeconds = (int)timeRemaining;
                    int minutes = totalSeconds / 60;
                    int seconds = totalSeconds % 60;
                    Color timerColor = (timeRemaining <= 15.0f) ? RED : RAYWHITE;

                    DrawText(TextFormat("TIME LEFT: %02d:%02d", minutes, seconds), screenWidth - 210, 18, 22, timerColor);

                } break;

                //Riddle screen - player installing fuse
                case FUSERIDDLE:
                {
                    DrawRectangle(0, 0, screenWidth, screenHeight, BLACK);
                    DrawRectangle(95, 110, 610, 360, DARKGRAY);
                    DrawRectangleLinesEx({95, 110, 610, 360}, 3.0f, ORANGE);  
                    
                    DrawText("ELECTRICAL BOX RIDDLE", 215, 138, 28, GOLD);
                    DrawText("I can fill a room, yet take up no space.", 145, 195, 20, RAYWHITE);
                    DrawText("Flip the switch and I chase the dark away.", 145, 225, 20, RAYWHITE);
                    DrawText("Type your answer and press Enter:", 145, 272, 18, LIGHTGRAY);

                    DrawRectangleRec(riddleInputRec, BLACK);
                    DrawRectangleLinesEx(riddleInputRec, 2.0f, riddleWrongFeedback ? RED : GOLD);
                    DrawText(TextFormat("%s_", riddleInput), (int)riddleInputRec.x + 14, (int)riddleInputRec.y + 11, 22, GOLD);

                    DrawText("For hint, press TAB", 265, 372, 18, LIGHTGRAY);

                    if (riddleWrongFeedback) {
                        DrawText("Incorrect answer - try again!", 265, 372, 18, RED);
                    }

                    DrawText("Right-Click to go back to the room", 245, 425, 16, LIGHTGRAY);

                    //Handle drawing dialog box
                    if (showRiddleHint) {
                        DrawRectangle(120, 470, 650, 100, Fade(DARKGRAY, 0.8f));
                        DrawRectangleLinesEx({120, 470, 650, 100}, 3.0f, WHITE);
                        DrawText(screenHintText, 140, 500, 20, WHITE);
                        DrawText("Left-Click to continue", 560, 540, 12, LIGHTGRAY);
                    }  

                    int totalSeconds = (int)timeRemaining;
                    int minutes = totalSeconds / 60;
                    int seconds = totalSeconds % 60;
                    Color timerColor = (timeRemaining <= 15.0f) ? RED : RAYWHITE;
                    DrawText(TextFormat("TIME LEFT: %02d:%02d", minutes, seconds), screenWidth - 210, 18, 22, timerColor);
                } break;

                //Safe Code Screen - player opening safe
                case SAFECODE:
                {
                    DrawRectangle(0, 0, screenWidth, screenHeight, BLACK);
                    DrawRectangle(95, 110, 610, 360, DARKGRAY);
                    DrawRectangleLinesEx({95, 110, 610, 360}, 3.0f, ORANGE);  
                    
                    DrawText("SAFE COMBINATION", 230, 138, 28, GOLD);
                    DrawText("Enter the code you spotted in the room.", 145, 195, 20, RAYWHITE);
                    DrawText("Type the digits and press Enter:", 145, 272, 18, LIGHTGRAY);

                    //Color order indicators
                    int circleY = 242;
                    int startCircleX = 325;
                    int circleSpacing = 50;
                    float circleRadius = 11.0f;

                    Color orderColors[4] = {MAROON, BLUE, DARKGREEN, DARKBROWN};
                    for (int i = 0; i < 4; i++) {
                        int cx = startCircleX + i * circleSpacing;
                        DrawCircle(cx, circleY, circleRadius, orderColors[i]);
                        DrawCircleLines(cx, circleY, circleRadius, BLACK);
                    }

                    DrawRectangleRec(safeInputRec, BLACK);
                    DrawRectangleLinesEx(safeInputRec, 2.0f, safeWrongFeedback ? RED : GOLD);
                    DrawText(TextFormat("%s_", safeInput), (int)safeInputRec.x + 14, (int)safeInputRec.y + 11, 22, GOLD);

                    if (safeWrongFeedback) {
                        DrawText("Wrong code - try again!", 265, 372, 18, RED);
                    }

                    DrawText("Right-Click to go back to the room", 245, 425, 16, LIGHTGRAY);
                    
                    //Handle drawing dialog box
                    if (showSafeHint) {
                        DrawRectangle(120, 470, 650, 100, Fade(DARKGRAY, 0.8f));
                        DrawRectangleLinesEx({120, 470, 650, 100}, 3.0f, WHITE);
                        DrawText(screenHintText, 140, 500, 20, WHITE);    
                        DrawText("Left-Click to continue", 560, 540, 12, LIGHTGRAY);
                    }  

                    int totalSeconds = (int)timeRemaining;
                    int minutes = totalSeconds / 60;
                    int seconds = totalSeconds % 60;
                    Color timerColor = (timeRemaining <= 15.0f) ? RED : RAYWHITE;
                    DrawText(TextFormat("TIME LEFT: %02d:%02d", minutes, seconds), screenWidth - 210, 18, 22, timerColor);

                } break;

                //Good ending screen - player escapes and has won the game! Congrats!
                case GOODENDING:
                {
                    DrawTexturePro(texGoodEnd,  {0.0f, 0.0f, (float)texGoodEnd.width, (float)texGoodEnd.height}, goodEndRec, {0.0f, 0.0f}, 0, WHITE);
                    DrawText("Congratulations! You escaped!", 130, 100, 36, BLACK);
                    DrawText("Enjoy your freedom.", 270, 140, 26, BLACK);
                    DrawText("Thanks for playing! We hope to see you again! :)", 100, 200, 26, BLACK);
                    //Recalculate time for ending scope
                    int totalSeconds = (int)(startTimeSeconds - timeRemaining);
                    if(totalSeconds < 0) {
                        totalSeconds = 0;
                    }
                    int minutes = totalSeconds / 60;
                    int seconds = totalSeconds % 60;
                    DrawText(
                        TextFormat("You escaped in %02d:%02d", minutes, seconds, "!" ), 150, 240, 26, BLACK
                    );
                } break;

                //Bad ending screen - player didn't escape
                case BADENDING:
                {
                    if(timeRemaining <= 0.0f && !escaped) {
                        DrawRectangle(0, 0, screenWidth, screenHeight, BLACK);
                        DrawText("TIME'S UP", 95, 160, 38, RED);
                        DrawText("The clock hit zero before you could open the door.", 95, 225, 22, LIGHTGRAY);
                        DrawText("Left-Click or Press Enter to Try Again", 95, 260, 22, LIGHTGRAY);
                    }
                } break;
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
    UnloadTexture(texGoodEnd);

    //Unload images
    UnloadTexture(texPole);
    UnloadTexture(texFuse);
    UnloadTexture(texKey);
    UnloadTexture(texBulb);

    CloseWindow();         // Close window and OpenGL context
    //--------------------------------------------------------------------------------------

    return 0;
}
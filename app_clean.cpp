#include <GL/glut.h>
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <cmath>
#include <ctime>

using namespace std;

// ===== Game States for Menu Navigation =====
enum GameState {
    STATE_MENU,
    STATE_LEVEL_SELECT,
    STATE_GAMEPLAY,
    STATE_GAMEOVER,
    STATE_COLOR_MENU,
    STATE_COLOR_PICK_BALL,
    STATE_COLOR_PICK_PADDLE,
    STATE_COLOR_PICK_BG
};
GameState currentState = STATE_MENU;

// ===== Screen Size =====
const int WIDTH = 800;
const int HEIGHT = 600;

// ===== Paddle =====
float paddleX = WIDTH / 2.0f - 50;
float paddleY = 30;
float paddleWidth = 100;
float paddleHeight = 15;
float paddleSpeed = 40;

// ===== Ball =====
float ballX, ballY;
float ballRadius = 8;
float ballSpeedX = 4;
float ballSpeedY = 4;

// ===== Game Logic =====
bool gameStarted = false; // Becomes true when user presses 'S'

// ===== Score, Lives & Level =====
int score = 0;
int highScore = 0;
int lives = 0;
int currentLevel = 1;

// ===== Colors =====
// Preset colors: 0:Red, 1:Green, 2:Blue, 3:Yellow, 4:White, 5:Black
const float colorPresets[6][3] = {
    {1.0, 0.2, 0.2}, // 0: Red
    {0.2, 1.0, 0.2}, // 1: Green
    {0.2, 0.2, 1.0}, // 2: Blue
    {1.0, 1.0, 0.2}, // 3: Yellow
    {1.0, 1.0, 1.0}, // 4: White
    {0.0, 0.0, 0.0}  // 5: Black
};
const string colorNames[6] = {"Red", "Green", "Blue", "Yellow", "White", "Black"};

// Default starting colors
float ballColor[3]   = {1.0, 0.2, 0.2}; // White
float paddleColor[3] = {0.8, 0.8, 0.8}; // Grey
float bgColor[3]     = {0.0, 0.0, 0.0}; // Black

// ===== Bricks =====
struct Brick {
    float x, y, w, h;
    bool alive;
    float color[3]; // Each brick has its own color
};
vector<Brick> bricks;


// ===== LEVEL MAPS =====
// 0=Empty, 1=Red, 2=Green, 3=Blue, 4=Yellow, 5=White
const int LEVEL_ROWS = 14;
const int LEVEL_COLS = 16;

const int level1_map[LEVEL_ROWS][LEVEL_COLS] = {
    {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
    {0,0,1,2,3,4,1,2,3,4,1,2,3,4,0,0},
    {0,0,2,3,4,1,2,3,4,1,2,3,4,1,0,0},
    {0,0,3,4,1,2,3,4,1,2,3,4,1,2,0,0},
    {0,0,4,1,2,3,4,1,2,3,4,1,2,3,0,0},
    {0,0,1,2,3,4,1,2,3,4,1,2,3,4,0,0},
    {0,0,2,3,4,1,2,3,4,1,2,3,4,1,0,0},
    {0,0,3,4,1,2,3,4,1,2,3,4,1,2,0,0},
    {0,0,4,1,2,3,4,1,2,3,4,1,2,3,0,0},
};

const int level2_map[LEVEL_ROWS][LEVEL_COLS] = {
    {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
    {0,1,2,3,4,0,0,0,0,0,0,1,2,3,4,0},
    {0,0,1,2,3,4,0,0,0,0,4,1,2,3,0,0},
    {0,0,0,1,2,3,4,0,0,4,3,1,2,0,0,0},
    {0,0,0,0,1,2,3,4,4,3,2,1,0,0,0,0},
    {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
    {0,4,3,2,1,0,0,0,0,0,0,4,3,2,1,0},
    {0,0,4,3,2,1,0,0,0,0,1,4,3,2,0,0},
    {0,0,0,4,3,2,1,0,0,1,2,4,3,0,0,0},
    {0,0,0,0,4,3,2,1,1,2,3,4,0,0,0,0},
};

const int level3_map[LEVEL_ROWS][LEVEL_COLS] = {
    {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
    {0,1,2,3,4,1,2,3,4,1,2,3,4,1,2,0},
    {0,2,3,4,1,2,3,4,1,2,3,4,1,2,3,0},
    {0,3,4,1,2,0,0,0,0,0,0,0,2,1,4,0},
    {0,4,1,2,3,0,0,0,0,0,0,0,3,2,1,0},
    {0,1,2,3,4,0,0,0,0,0,0,0,4,3,2,0},
    {0,2,3,4,1,0,0,0,0,0,0,0,1,4,3,0},
    {0,3,4,1,2,0,0,0,0,0,0,0,2,1,4,0},
    {0,4,1,2,3,0,0,0,0,0,0,0,3,2,1,0},
    {0,1,2,3,4,1,2,3,4,1,2,3,4,1,2,0},
    {0,2,3,4,1,2,3,4,1,2,3,4,1,2,3,0},
};

// ===== Function Prototypes =====
void initBricks(int level);
void drawBricks();
void resetBallAndPaddle();
void startGame();
void saveHighScore();
void loadHighScore();
void updateGame();
void drawText(float x, float y, const string& text, void* font = GLUT_BITMAP_HELVETICA_18);
void setColor(float* dest, int colorIndex);


// ===== Set Color Utility =====
void setColor(float* dest, int colorIndex) {
    if (colorIndex >= 0 && colorIndex < 6) {
        dest[0] = colorPresets[colorIndex][0];
        dest[1] = colorPresets[colorIndex][1];
        dest[2] = colorPresets[colorIndex][2];
    }
}

// ===== Draw Text =====
void drawText(float x, float y, const string& text, void* font) {
    glRasterPos2f(x, y);
    for (char c : text) {
        glutBitmapCharacter(font, c);
    }
}

// ===== Initialize Bricks from Level Map =====
void initBricks(int level) {
    bricks.clear();
    const int (*current_map)[LEVEL_COLS];

    if (level == 1) current_map = level1_map;
    else if (level == 2) current_map = level2_map;
    else current_map = level3_map;

    float brickW = (float)WIDTH / LEVEL_COLS;
    float brickH = 20;
    float startY = HEIGHT - 80;

    for (int r = 0; r < LEVEL_ROWS; r++) {
        for (int c = 0; c < LEVEL_COLS; c++) {
            int colorCode = current_map[r][c];
            if (colorCode > 0) { // If not an empty space
                Brick b;
                b.x = c * brickW;
                b.y = startY - r * brickH;
                b.w = brickW - 1;
                b.h = brickH - 1;
                b.alive = true;
                // colorCode-1 because our map uses 1-5, but array is 0-4
                setColor(b.color, colorCode - 1);
                bricks.push_back(b);
            }
        }
    }
}


// ===== Draw Bricks =====
void drawBricks() {
    for (const auto& b : bricks) {
        if (b.alive) {
            glColor3fv(b.color); // Use the brick's individual color
            glBegin(GL_QUADS);
            glVertex2f(b.x, b.y);
            glVertex2f(b.x + b.w, b.y);
            glVertex2f(b.x + b.w, b.y + b.h);
            glVertex2f(b.x, b.y + b.h);
            glEnd();
        }
    }
}

// ===== Reset Ball and Paddle (for new life) =====
void resetBallAndPaddle() {
    gameStarted = false;
    paddleX = WIDTH / 2.0f - paddleWidth / 2.0f;
    ballX = WIDTH / 2.0f;
    ballY = paddleY + paddleHeight + ballRadius + 5;
    ballSpeedX = (rand() % 2 == 0) ? 4.0f : -4.0f;
    ballSpeedY = 4.0f;
}

// ===== Start Game (for new game) =====
void startGame() {
    score = 0;
    lives = 0;
    initBricks(currentLevel);
    resetBallAndPaddle();
    currentState = STATE_GAMEPLAY;
}

// ===== Save/Load High Score =====
void saveHighScore() {
    if (score > highScore) {
        highScore = score;
        ofstream file("highscore.txt");
        if (file.is_open()) { file << highScore; file.close(); }
    }
}

void loadHighScore() {
    ifstream file("highscore.txt");
    if (file.is_open()) { file >> highScore; file.close(); }
}

// ===== Main Game Logic Update =====
void updateGame() {
    if (currentState != STATE_GAMEPLAY || !gameStarted) {
        glutPostRedisplay();
        return;
    }

    // Update ball position based on current speed
    ballX += ballSpeedX;
    ballY += ballSpeedY;

    // Bounce off left/right walls
    if (ballX - ballRadius <= 0 || ballX + ballRadius >= WIDTH)
        ballSpeedX *= -1;

    // Bounce off top wall
    if (ballY + ballRadius >= HEIGHT)
        ballSpeedY *= -1;

    // --- Paddle collision check (prioritize collision before life loss) ---
    if (ballSpeedY < 0 &&
        (ballY - ballRadius) <= (paddleY + paddleHeight) &&
        (ballY - ballRadius) >= paddleY &&
         ballX >= paddleX &&
         ballX <= paddleX + paddleWidth)
    {
        // Compute relative hit location on the paddle [0,1]
        float hitPos = (ballX - paddleX) / paddleWidth;
        float maxBounceAngle = 60.0f * (M_PI / 180.0f);
        float bounceAngle = (hitPos - 0.5f) * 2 * maxBounceAngle;
        
        // Calculate current speed magnitude
        float speed = sqrt(ballSpeedX * ballSpeedX + ballSpeedY * ballSpeedY);
        ballSpeedX = speed * sin(bounceAngle);
        ballSpeedY = speed * cos(bounceAngle);
        
        // Always ensure upward motion
        if (ballSpeedY < 0)
            ballSpeedY = fabs(ballSpeedY);
        
        // Adjust ball to just above paddle to avoid re-collision in the same frame
        ballY = paddleY + paddleHeight + ballRadius;
    }
    
    // Now check if ball falls below the paddle (i.e. off-screen)
    if (ballY + ballRadius < 0) {
        lives=lives -0;
        if (lives <= 0) {
            saveHighScore();
            currentState = STATE_GAMEOVER;
        } else {
            resetBallAndPaddle();
        }
    }
    
    // Check brick collisions
    bool allBricksBroken = true;
    for (auto& b : bricks) {
        if (b.alive) {
            allBricksBroken = false;
            if (ballX + ballRadius > b.x && ballX - ballRadius < b.x + b.w &&
                ballY + ballRadius > b.y && ballY - ballRadius < b.y + b.h)
            {
                float overlapLeft   = fabs((ballX + ballRadius) - b.x);
                float overlapRight  = fabs((b.x + b.w) - (ballX - ballRadius));
                float overlapTop    = fabs((b.y + b.h) - (ballY - ballRadius));
                float overlapBottom = fabs((ballY + ballRadius) - b.y);
                
                float minOverlap = min(min(overlapLeft, overlapRight), min(overlapTop, overlapBottom));
                if (minOverlap == overlapLeft)
                    ballSpeedX = -fabs(ballSpeedX);
                else if (minOverlap == overlapRight)
                    ballSpeedX = fabs(ballSpeedX);
                else if (minOverlap == overlapTop)
                    ballSpeedY = fabs(ballSpeedY);
                else if (minOverlap == overlapBottom)
                    ballSpeedY = -fabs(ballSpeedY);
                
                // Clamp ball speed (normalize to desiredSpeed)
                float speed = sqrt(ballSpeedX * ballSpeedX + ballSpeedY * ballSpeedY);
                float desiredSpeed = 4.0f;
                ballSpeedX = (ballSpeedX / speed) * desiredSpeed;
                ballSpeedY = (ballSpeedY / speed) * desiredSpeed;
                
                b.alive = false;
                score += 10;
                break; // Process one brick collision per update
            }
        }
    }
    if (allBricksBroken) {
        saveHighScore();
        currentState = STATE_GAMEOVER;
    }
    
    glutPostRedisplay();
}

// Timer callback: update game and schedule next timer event
void timerCallback(int value) {
    updateGame();
    glutTimerFunc(16, timerCallback, 0); // roughly 60 FPS
}

// ===== Ball Update Logic =====
void updateBall() {
    // Update ball position
    ballX += ballSpeedX;
    ballY += ballSpeedY;
    
    // Bounce off left/right walls
    if (ballX - ballRadius < 0 || ballX + ballRadius > WIDTH) {
        ballSpeedX = -ballSpeedX;
    }
    
    // Bounce off top wall
    if (ballY + ballRadius > HEIGHT) {
        ballSpeedY = -ballSpeedY;
    }
    
    // Paddle collision check (improved hit sensitivity)
    if ( ballY - ballRadius <= paddleY + paddleHeight &&
         ballY - ballRadius >= paddleY &&
         ballX >= paddleX &&
         ballX <= paddleX + paddleWidth ) {
         
         // Calculate the relative hit position [0, 1] across the paddle
         float hitPos = (ballX - paddleX) / paddleWidth;
         
         // Map hitPos to a bounce angle.
         // Center (0.5) gives a near vertical bounce; edges result in larger angles.
         float maxBounceAngle = 60.0f * (M_PI / 180.0f); // 60 degrees in radians
         float bounceAngle = (hitPos - 0.5f) * 2 * maxBounceAngle;
         
         // Calculate the current speed (magnitude)
         float speed = sqrt(ballSpeedX * ballSpeedX + ballSpeedY * ballSpeedY);
         
         // Update speeds based on the new angle.
         ballSpeedX = speed * sin(bounceAngle);
         ballSpeedY = speed * cos(bounceAngle);
         
         // Ensure that the ball always moves upward after a paddle hit.
         if (ballSpeedY < 0)
             ballSpeedY = fabs(ballSpeedY);
         
         // Adjust ball position to avoid multiple collisions in a single frame
         ballY = paddleY + paddleHeight + ballRadius;
    }
    
    // (Optional) Handle ball falling below the paddle (missed hit) logic here...
}


// ===== Draw Scenes =====
void drawMenu() {
    drawText(WIDTH/2.0f - 80, HEIGHT/2.0f + 70, "BRICK BREAKER", GLUT_BITMAP_TIMES_ROMAN_24);
    drawText(WIDTH/2.0f - 70, HEIGHT/2.0f + 20, "1. Start Game");
    drawText(WIDTH/2.0f - 70, HEIGHT/2.0f - 20, "2. Change Colors");
    drawText(WIDTH/2.0f - 70, HEIGHT/2.0f - 60, "3. Exit");
    drawText(20, 20, "High Score: " + to_string(highScore));
}

void drawLevelSelect() {
    drawText(WIDTH/2.0f - 80, HEIGHT/2.0f + 70, "SELECT A LEVEL", GLUT_BITMAP_TIMES_ROMAN_24);
    drawText(WIDTH/2.0f - 50, HEIGHT/2.0f + 20, "1. Level 1");
    drawText(WIDTH/2.0f - 50, HEIGHT/2.0f - 20, "2. Level 2");
    drawText(WIDTH/2.0f - 50, HEIGHT/2.0f - 60, "3. Level 3");
    drawText(WIDTH/2.0f - 90, HEIGHT/2.0f - 120, "Press a number to begin...");
}

void drawColorMenu() {
    drawText(WIDTH/2.0f - 100, HEIGHT/2.0f + 70, "COLOR OPTIONS", GLUT_BITMAP_TIMES_ROMAN_24);
    drawText(WIDTH/2.0f - 90, HEIGHT/2.0f + 20, "1. Change Ball Color");
    drawText(WIDTH/2.0f - 90, HEIGHT/2.0f - 20, "2. Change Paddle Color");
    drawText(WIDTH/2.0f - 90, HEIGHT/2.0f - 60, "3. Change Background Color");
    drawText(WIDTH/2.0f - 90, HEIGHT/2.0f - 120, "4. Back to Main Menu");
}

void drawColorPicker(const string& item_name) {
    drawText(WIDTH/2.0f - 120, HEIGHT/2.0f + 100, "Choose Color for " + item_name, GLUT_BITMAP_TIMES_ROMAN_24);
    for (int i = 0; i < 6; i++) {
        // Draw small color preview box
        glColor3fv(colorPresets[i]);
        glBegin(GL_QUADS);
        glVertex2f(WIDTH/2.0f - 100, HEIGHT/2.0f + 55 - (i * 40));
        glVertex2f(WIDTH/2.0f - 80, HEIGHT/2.0f + 55 - (i * 40));
        glVertex2f(WIDTH/2.0f - 80, HEIGHT/2.0f + 35 - (i * 40));
        glVertex2f(WIDTH/2.0f - 100, HEIGHT/2.0f + 35 - (i * 40));
        glEnd();
        // Draw text
        glColor3f(1,1,1);
        drawText(WIDTH/2.0f - 60, HEIGHT/2.0f + 40 - (i * 40), to_string(i + 1) + ". " + colorNames[i]);
    }
     drawText(WIDTH/2.0f - 90, HEIGHT/2.0f - 180, "7. Back to Color Menu");
}

void drawGameOver() {
    glColor3f(1, 0, 0);
    drawText(WIDTH/2.0f - 60, HEIGHT/2.0f + 50, "GAME OVER", GLUT_BITMAP_TIMES_ROMAN_24);
    glColor3f(1, 1, 1);
    drawText(WIDTH/2.0f - 80, HEIGHT/2.0f + 10, "Final Score: " + to_string(score));
    drawText(WIDTH/2.0f - 80, HEIGHT/2.0f - 20, "High Score: " + to_string(highScore));
    drawText(WIDTH/2.0f - 80, HEIGHT/2.0f - 70, "1. Return to Menu");
    drawText(WIDTH/2.0f - 80, HEIGHT/2.0f - 100, "2. Exit");
}

void drawGame() {
    // Draw paddle
    glColor3fv(paddleColor);
    glBegin(GL_QUADS);
    glVertex2f(paddleX, paddleY);
    glVertex2f(paddleX + paddleWidth, paddleY);
    glVertex2f(paddleX + paddleWidth, paddleY + paddleHeight);
    glVertex2f(paddleX, paddleY + paddleHeight);
    glEnd();

    // Draw ball
    glColor3fv(ballColor);
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(ballX, ballY);
    for (int i = 0; i <= 360; i++) {
        float angle = i * 3.14159f / 180.0f;
        glVertex2f(ballX + cos(angle) * ballRadius, ballY + sin(angle) * ballRadius);
    }
    glEnd();

    drawBricks();

    glColor3f(1, 1, 1);
    drawText(10, HEIGHT - 25, "Score: " + to_string(score));
    drawText(WIDTH - 120, HEIGHT - 25, "Lives: " + to_string(lives));
    drawText(WIDTH / 2.0f - 50, HEIGHT - 25, "Level: " + to_string(currentLevel));

    if (!gameStarted) {
        drawText(WIDTH / 2.0f - 80, HEIGHT / 2.0f, "Press 'S' to Start", GLUT_BITMAP_TIMES_ROMAN_24);
    }
}

// ===== Main Display Function =====
void display() {
    glClearColor(bgColor[0], bgColor[1], bgColor[2], 1.0);
    glClear(GL_COLOR_BUFFER_BIT);
    glColor3f(1,1,1); // Default draw color to white

    switch(currentState) {
        case STATE_MENU:          drawMenu(); break;
        case STATE_LEVEL_SELECT:  drawLevelSelect(); break;
        case STATE_GAMEPLAY:      drawGame(); break;
        case STATE_GAMEOVER:      drawGameOver(); break;
        case STATE_COLOR_MENU:    drawColorMenu(); break;
        case STATE_COLOR_PICK_BALL: drawColorPicker("Ball"); break;
        case STATE_COLOR_PICK_PADDLE: drawColorPicker("Paddle"); break;
        case STATE_COLOR_PICK_BG: drawColorPicker("Background"); break;
    }
    glutSwapBuffers();
}

// ===== Keyboard Input =====
void keyboard(unsigned char key, int, int) {
    switch (currentState) {
        case STATE_MENU:
            if (key == '1') currentState = STATE_LEVEL_SELECT;
            else if (key == '2') currentState = STATE_COLOR_MENU;
            else if (key == '3' || key == 27) exit(0);
            break;
        case STATE_LEVEL_SELECT:
            if (key >= '1' && key <= '3') {
                currentLevel = key - '0'; // Convert char '1' to int 1
                startGame();
            }
            break;
        case STATE_GAMEOVER:
            if (key == '1') { currentState = STATE_MENU; loadHighScore(); }
            else if (key == '2' || key == 27) exit(0);
            break;
        case STATE_GAMEPLAY:
            if ((key == 's' || key == 'S') && !gameStarted) gameStarted = true;
            break;
        case STATE_COLOR_MENU:
            if (key == '1') currentState = STATE_COLOR_PICK_BALL;
            else if (key == '2') currentState = STATE_COLOR_PICK_PADDLE;
            else if (key == '3') currentState = STATE_COLOR_PICK_BG;
            else if (key == '4') currentState = STATE_MENU;
            break;
        case STATE_COLOR_PICK_BALL:
            if(key >='1' && key <='6') setColor(ballColor, key - '1');
            if(key >='1' && key <='7') currentState = STATE_COLOR_MENU;
            break;
        case STATE_COLOR_PICK_PADDLE:
            if(key >='1' && key <='6') setColor(paddleColor, key - '1');
            if(key >='1' && key <='7') currentState = STATE_COLOR_MENU;
            break;
        case STATE_COLOR_PICK_BG:
             if(key >='1' && key <='6') setColor(bgColor, key - '1');
             if(key >='1' && key <='7') currentState = STATE_COLOR_MENU;
            break;
    }
}

// ===== Mouse Motion for Paddle Control =====
void mouseMotion(int x, int y) {
    if (currentState == STATE_GAMEPLAY) {
        // Convert mouse x coordinate to paddle position
        // Mouse coordinates are from 0 to WIDTH, paddle should stay within bounds
        paddleX = x - paddleWidth / 2.0f;
        
        // Keep paddle within screen bounds
        if (paddleX < 0) paddleX = 0;
        if (paddleX + paddleWidth > WIDTH) paddleX = WIDTH - paddleWidth;
        
        // If game hasn't started, keep ball centered on paddle
        if (!gameStarted) {
            ballX = paddleX + paddleWidth / 2.0f;
        }
        
        glutPostRedisplay(); // Redraw the screen
    }
}

// ===== Special Keys (Arrow Keys) - Keep as backup =====
void specialKeys(int key, int, int) {
    if (currentState == STATE_GAMEPLAY) {
        if (key == GLUT_KEY_LEFT && paddleX > 0) paddleX -= paddleSpeed;
        if (key == GLUT_KEY_RIGHT && paddleX + paddleWidth < WIDTH) paddleX += paddleSpeed;
        if (!gameStarted) ballX = paddleX + paddleWidth / 2.0f;
    }
}

// ===== Main Function =====
int main(int argc, char** argv) {
    srand(time(0));
    loadHighScore();

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(WIDTH, HEIGHT);
    glutCreateWindow("Brick Breaker Deluxe");
    gluOrtho2D(0, WIDTH, 0, HEIGHT);

    glutDisplayFunc(display);
    glutKeyboardFunc(keyboard);
    glutSpecialFunc(specialKeys);
    glutPassiveMotionFunc(mouseMotion);
    glutMotionFunc(mouseMotion);
    
    // Remove glutIdleFunc(updateGame) and use timer-based updates instead
    glutTimerFunc(0, timerCallback, 0);

    resetBallAndPaddle();
    glutMainLoop();
    return 0;
}
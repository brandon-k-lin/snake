const byte ANODE_PINS[8] = {6, 7, 8, 9, 10, 11, 12, 13};
const byte CATHODE_PINS[8] = {A3, A2, A1, A0, 5, 4, 3, 2};
byte snakeX[64];
byte snakeY[64];
byte snakeLen;
int dirX = 1;
int dirY = 0;
byte foodX;
byte foodY;
long lastMove;
byte grid[8][8];

void display() {
  for (byte i = 0; i < 8; i++) {
    for (byte j = 0; j < 8; j++) {
      if (grid[i][j] || (i == foodX && j == foodY)) {
        digitalWrite(CATHODE_PINS[j], LOW);
      } else {
        digitalWrite(CATHODE_PINS[j], HIGH);
      }
    }
    digitalWrite(ANODE_PINS[i], LOW);
    delayMicroseconds(300);
    digitalWrite(ANODE_PINS[i], HIGH);
  }
}

void spawnFood() {
  do {
    foodX = random(8);
    foodY = random(8);
  } while (grid[foodX][foodY]);
}

void initGame() {
  for (byte i = 0; i < 8; i++) {
      for (byte j = 0; j < 8; j++) {
          grid[i][j] = 0;
      }
  }  
  snakeLen = 3;
  snakeX[0] = 4; snakeY[0] = 4;
  snakeX[1] = 3; snakeY[1] = 4;
  snakeX[2] = 2; snakeY[2] = 4;
  grid[4][4] = grid[3][4] = grid[2][4] = 1;
  dirX = 1; dirY = 0;
  spawnFood();
  lastMove = millis();
}

void setup() {
  for (byte i = 0; i < 8; i++) {
    pinMode(ANODE_PINS[i], OUTPUT); 
    digitalWrite(ANODE_PINS[i], HIGH);
    pinMode(CATHODE_PINS[i], OUTPUT); 
    digitalWrite(CATHODE_PINS[i], HIGH);
  }
  initGame();
}

void readJoystick() {
  int jx = -(analogRead(A4) - 512);
  int jy = -(analogRead(A5) - 512);
  if (abs(jx) > abs(jy)) {
    if (jx >  300 && dirX != -1) { dirX =  1; dirY = 0; }
    if (jx < -300 && dirX !=  1) { dirX = -1; dirY = 0; }
  } else {
    if (jy >  300 && dirY != -1) { dirX = 0; dirY =  1; }
    if (jy < -300 && dirY !=  1) { dirX = 0; dirY = -1; }
  }
}

void moveSnake() {
  int nx = snakeX[0] + dirX;
  int ny = snakeY[0] + dirY;

  if (nx < 0 || nx >= 8 || ny < 0 || ny >= 8 || grid[nx][ny]) {
    initGame();
    return;
  }

  if (nx == foodX && ny == foodY) {
    snakeLen++;
    spawnFood();
  } else {
    grid[snakeX[snakeLen-1]][snakeY[snakeLen-1]] = 0;
  }

  for (int i = snakeLen - 1; i > 0; i--) {
    snakeX[i] = snakeX[i-1];
    snakeY[i] = snakeY[i-1];
  }
  snakeX[0] = nx;
  snakeY[0] = ny;
  grid[nx][ny] = 1;
}

void loop() {
  readJoystick();
  if (millis() - lastMove >= 300) {
    moveSnake();
    lastMove = millis();
  }
  display();
}
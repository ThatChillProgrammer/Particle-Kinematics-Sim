#include <ctime>
#include <iostream>
#include "../include/raylib.h"
#include <random>
#include <vector>
#include <cmath>

const float gravity = 981;
const int screenWidth = 800;
const int screenHeight = 600;

struct Ball {
  Vector2 Position;
  Vector2 Velocity;
  Vector2 Acceleration;
  float Radius;
  float Mass;
  float Restotution;
  float Friction;
  Color BallColor;
  bool spawn=false;
};

unsigned char retRandNum () {
  srand(static_cast<unsigned int>(time(nullptr)));
  std::random_device rd;
  std::mt19937 gen(rd());
  std::uniform_int_distribution<int> dist(0, 255);
  return unsigned(char(dist(gen)));
}
float retRandFloat () {
  srand(static_cast<unsigned int>(time(nullptr)));
  std::random_device rd;
  std::mt19937 gen(rd());
  std::uniform_int_distribution<int> dist(-5000, 5000);
  return float(dist(gen));
}

void getVelocityPos(Ball &ball, float time) {
  ball.Velocity.y = ball.Velocity.y + (gravity*time);
  ball.Position.y = ball.Position.y + (ball.Velocity.y * time);
  if (ball.Position.y >= screenHeight-ball.Radius) {
    ball.Position.y=screenHeight-ball.Radius;
    ball.Velocity.y = -ball.Velocity.y*ball.Restotution;
    int testBallVelX = int(ball.Velocity.x);
    if (testBallVelX > 0) {
      ball.Acceleration.x = (-ball.Friction)/ball.Mass;
    } else if (testBallVelX < 0) {
      ball.Acceleration.x = (ball.Friction)/ball.Mass;
    } else {
      ball.Acceleration.x = 0;
      ball.Velocity.x = 0;
    }
  }
  if (ball.Position.y <= ball.Radius) {
    ball.Acceleration.x = 0;
    ball.Position.y = ball.Radius;
    ball.Velocity.y = -ball.Velocity.y*ball.Restotution;
  }


  ball.Velocity.x = ball.Velocity.x + (ball.Acceleration.x*time);
  ball.Position.x = ball.Position.x + (ball.Velocity.x * time);

  if (ball.Position.x >= screenWidth-ball.Radius) {
    ball.Position.x=screenWidth-ball.Radius;
    ball.Velocity.x = -ball.Velocity.x*ball.Restotution;
  }
  if (ball.Position.x <= ball.Radius) {
    ball.Position.x = ball.Radius;
    ball.Velocity.x = -ball.Velocity.x*ball.Restotution;
  }
}

int main() {
  SetConfigFlags(FLAG_MSAA_4X_HINT);
  InitWindow(screenWidth, screenHeight, "Project");
  SetTargetFPS(120);


  int numberOfBalls = 1000;
  std::vector<Ball> balls;
  for (int i=0;i<numberOfBalls;i++) {
    Ball cball;
    cball.Position = {400,20};
    cball.Velocity = {retRandFloat(),retRandFloat()};
    cball.Acceleration = {0,9.8};
    cball.Radius = 5;
    cball.Mass = 1;
    cball.Restotution = 0.84;
    cball.Friction = 5;
    cball.BallColor = {retRandNum(),retRandNum(),retRandNum(),255};
    balls.push_back(cball);
  }

  float timeLastSpawned = 0;
  float numberOfBallsSpawned = 0;

  while (!WindowShouldClose()) {
    BeginDrawing();
    ClearBackground(WHITE);
    for (int i=0;i<numberOfBalls;i++) {
      if (balls[i].spawn==true){
        DrawCircle(balls[i].Position.x, balls[i].Position.y, balls[i].Radius, balls[i].BallColor);
      }
      if (balls[i].spawn==false && GetTime()-timeLastSpawned>=0.01){
        DrawCircle(balls[i].Position.x, balls[i].Position.y, balls[i].Radius, balls[i].BallColor);
        timeLastSpawned = GetTime();
        balls[i].spawn=true;
      }
    }
    EndDrawing();
    float time = GetFrameTime();
    for (int i=0;i<numberOfBalls;i++) {
      if (balls[i].spawn==true){
        getVelocityPos(balls[i],time);
      }
    }

  }

  CloseWindow();
  return 0;
}

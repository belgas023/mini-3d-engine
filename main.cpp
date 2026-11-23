#include "cmath"
#include "raylib.h"
#include <array>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

const int screenWidth = 800;
const int screenHeight = 450;

struct Object {
  std::vector<Vector3> vertices;
  std::vector<std::array<int, 3>> faces;
};

Object loadObj(string filename) {
  Object obj;
  ifstream inputFile(filename);
  string line;

  while (getline(inputFile, line)) {
    char firstChar = line[0];

    if (firstChar == 'v') { // vertices
      stringstream ss(line);
      char firstChar2;
      float x, y, z;
      ss >> firstChar2 >> x >> y >> z;
      obj.vertices.push_back({x, y, z});

    } else if (firstChar == 'f') { // triangles
      stringstream ss(line);
      char firstChar2;
      int i, j, k;
      ss >> firstChar2 >> i >> j >> k;
      obj.faces.push_back({i, j, k});
    };
  };

  // origin added
  obj.vertices.push_back({0, 0, 0});

  std::cout << filename << " loaded\n";
  inputFile.close();

  return obj;
};

Vector3 rotation(Vector3 vertex, Vector3 angle) {

  Vector3 positionPostRotationXaxis = {
      vertex.x, vertex.z * sinf(angle.x) + vertex.y * cosf(angle.x),
      vertex.z * cosf(angle.x) - vertex.y * sinf(angle.x)};

  vertex = positionPostRotationXaxis;

  Vector3 positionPostRotationYaxis = {
      vertex.x * cosf(angle.y) - vertex.z * sinf(angle.y), vertex.y,
      vertex.x * sinf(angle.y) + vertex.z * cosf(angle.y)};

  vertex = positionPostRotationYaxis;

  Vector3 positionPostRotationZaxis = {
      vertex.x * cosf(angle.z) - vertex.y * sinf(angle.z),
      vertex.x * sinf(angle.z) + vertex.y * cosf(angle.z), vertex.z};

  vertex = positionPostRotationZaxis;

  return vertex;
};

Vector3 project(Vector3 vertex, Vector3 angle, Vector3 translations) {
  // 1. rotation
  vertex = rotation(vertex, angle);

  // 2. translations
  vertex.x += translations.x;
  vertex.y += translations.y;
  vertex.z += translations.z;

  // 3. perspective
  float focal = 300.0f;
  vertex = {vertex.x * focal / vertex.z, vertex.y * focal / vertex.z, vertex.z};

  // 4. scaled
  vertex = {vertex.x + screenWidth / 2.0f, vertex.y + screenHeight / 2.0f,
            vertex.z};

  return vertex;
};

int main(void) {

  InitWindow(screenWidth, screenHeight, "Test raylib");

  SetTargetFPS(60);

  Object file = loadObj("obj/cube.obj");
  Vector3 angle = {0, 0, 0};
  Vector3 translations = {0, 0, 3};

  for (int i; i < file.vertices.size(); i++) {
    std::cout << file.vertices[i].x << ", " << file.vertices[i].y << ", "
              << file.vertices[i].z << "\n";
  };

  while (!WindowShouldClose()) {

    float rotationSpeed = 5;
    float dt = GetFrameTime();

    // step1: update
    if (IsKeyDown(KEY_RIGHT))
      angle.y += rotationSpeed * dt;
    else if (IsKeyDown(KEY_LEFT))
      angle.y -= rotationSpeed * dt;
    else if (IsKeyDown(KEY_UP))
      angle.x += rotationSpeed * dt;
    else if (IsKeyDown(KEY_DOWN))
      angle.x -= rotationSpeed * dt;

    else if (IsKeyDown(KEY_D))
      translations.x -= rotationSpeed * dt;
    else if (IsKeyDown(KEY_A))
      translations.x += rotationSpeed * dt;
    else if (IsKeyDown(KEY_W))
      translations.y += rotationSpeed * dt;
    else if (IsKeyDown(KEY_S))
      translations.y -= rotationSpeed * dt;

    else if (IsKeyDown(KEY_Q))
      translations.z += 0.2;
    else if (IsKeyDown(KEY_E))
      translations.z -= 0.2;

    // step2: draw
    BeginDrawing();

    ClearBackground({84, 84, 84});

    // vertices loop

    for (int i = 0; i < file.vertices.size(); i++) {
      Vector3 vertex = project(file.vertices[i], angle, translations);

      DrawCircle(vertex.x, vertex.y, 3 / std::abs(vertex.z) + 1, GREEN);
    };

    // edges loop
    for (int i = 0; i < file.faces.size(); i++) {
      Vector3 vertexA =
          project(file.vertices[file.faces[i][0] - 1], angle, translations);
      Vector3 vertexB =
          project(file.vertices[file.faces[i][1] - 1], angle, translations);
      Vector3 vertexC =
          project(file.vertices[file.faces[i][2] - 1], angle, translations);

      DrawLine(vertexA.x, vertexA.y, vertexB.x, vertexB.y, GREEN);
      DrawLine(vertexB.x, vertexB.y, vertexC.x, vertexC.y, GREEN);
      DrawLine(vertexC.x, vertexC.y, vertexA.x, vertexA.y, GREEN);
    };

    DrawText(TextFormat("angle x: %f", angle.x), 0, 0, 25, BLACK);
    DrawText(TextFormat("angle y: %f", angle.y), 0, 20, 25, BLACK);
    DrawText(TextFormat("angle z: %f", angle.z), 0, 40, 25, BLACK);
    DrawText(TextFormat("sizeof vertices: %d", file.vertices.size()), 0, 60, 25,
             BLACK);
    DrawText(TextFormat("x: %f", translations.x), screenWidth - 150, 0, 25,
             BLACK);
    DrawText(TextFormat("y: %f", translations.y), screenWidth - 150, 20, 25,
             BLACK);
    DrawText(TextFormat("z: %f", translations.z), screenWidth - 150, 40, 25,
             BLACK);

    EndDrawing();
  }

  CloseWindow();

  return 0;
}

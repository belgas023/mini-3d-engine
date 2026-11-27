#include "cmath"
#include "raylib.h"
#include <array>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

// TODO
// + clipping
// + handle every polygones (not only w/ 4 vertices)
// + camera movement
// + textures

using namespace std;

const int screenWidth = 800;
const int screenHeight = 450;

struct Object {
  std::vector<Vector3> vertices;
  std::vector<std::vector<int>> polygones;
};

Object loadObj(string filename) {
  Object obj;
  ifstream inputFile(filename);
  string line;
  string element;

  while (getline(inputFile, line)) {
    char firstChar = line[0];

    if (firstChar == 'v') { // vertices
      stringstream ss(line);
      char firstChar2;
      float x, y, z;
      ss >> firstChar2 >> x >> y >> z;
      obj.vertices.push_back({x, y, z});

    } else if (firstChar == 'f') { // polygones 4 vertex
      stringstream ss(line);
      char firstChar2;
      string i, j, k, l;
      // on remplie les valeurs avant de les mettre dans l'array
      ss >> firstChar2 >> i >> j >> k >> l;
      std::array<string, 4> elements = {i, j, k, l};
      std::vector<int> vertexLine;
      for (int i = 0; i <= elements.size() - 1; i++) {
        int a, b, c;
        // a -> vertex , b -> vt etc... (b et c inutile)
        // elements -> 432/7610/5660 517/7611/5657 2541/7612/5656 1362/7613/5659
        // element -> 432/7610/5660
        //             a    b   c
        stringstream ss2(elements[i]);
        getline(ss2, element, '/');
        stringstream ss3(element);
        ss3 >> a >> b >> c;
        vertexLine.push_back(a);
      };
      std::vector<int> temp;
      for (int i = 0; i <= vertexLine.size() - 1; i++)
        temp.push_back(vertexLine[i]);

      obj.polygones.push_back(temp);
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

int main(int argc, char *argv[]) {

  InitWindow(screenWidth, screenHeight, "Test raylib");

  SetTargetFPS(60);

  if (argc < 2)
    std::cout << "Usage: ./main <file.obj>" << endl;

  // argv[0] -> ./main, argv[1] -> <file.obj>
  const char *filePath = argv[1];
  Object file = loadObj(filePath);
  Vector3 angle = {0, 0, 0};
  Vector3 translations = {0, 0, 3};

  //  for (int i; i < file.vertices.size(); i++) {
  //    std::cout << file.vertices[i].x << ", " << file.vertices[i].y << ", "
  //              << file.vertices[i].z << "\n";
  //  };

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
      translations.y -= rotationSpeed * dt;
    else if (IsKeyDown(KEY_S))
      translations.y += rotationSpeed * dt;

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

      if (vertex.z > 0)
        DrawCircle(vertex.x, vertex.y, 3 / std::abs(vertex.z) + 1, GREEN);
    };

    // polygones edges loop
    for (int i = 0; i < file.polygones.size(); i++) {
      Vector3 vertexA =
          project(file.vertices[file.polygones[i][0] - 1], angle, translations);
      Vector3 vertexB =
          project(file.vertices[file.polygones[i][1] - 1], angle, translations);
      Vector3 vertexC =
          project(file.vertices[file.polygones[i][2] - 1], angle, translations);
      Vector3 vertexD =
          project(file.vertices[file.polygones[i][3] - 1], angle, translations);

      if ((vertexA.z > 0) && (vertexB.z > 0) && (vertexC.z > 0) &&
          (vertexD.z > 0)) {
        DrawLine(vertexA.x, vertexA.y, vertexB.x, vertexB.y, GREEN);
        DrawLine(vertexB.x, vertexB.y, vertexC.x, vertexC.y, GREEN);
        DrawLine(vertexC.x, vertexC.y, vertexD.x, vertexD.y, GREEN);
        DrawLine(vertexD.x, vertexC.y, vertexA.x, vertexA.y, GREEN);
      }

      Vector2 ptA = {vertexA.x, vertexA.y};
      Vector2 ptB = {vertexB.x, vertexB.y};
      Vector2 ptC = {vertexC.x, vertexC.y};
      Vector2 ptD = {vertexD.x, vertexD.y};
      // DrawTriangle(ptA, ptB, ptC, GREEN);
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

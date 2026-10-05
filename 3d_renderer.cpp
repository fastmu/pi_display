#include "3d_renderer.h"
#include "TFT_eSPI.h"

// Translate buffer in 3 dimensions
void Renderer3D::translate(int n, float* arr, float x, float y, float z) {
  for (int i = 0; i < 3 * n; i += 3) {
    arr[i] += x;
    arr[i + 1] += y;
    arr[i + 2] += z;
  }
}

// Rotate buffer along X axis
void Renderer3D::rotateX(int n, float* arr, float theta) {
  for (int i = 0; i < 3 * n; i += 3) {
    float y = cos(theta) * arr[i + 1] - sin(theta) * arr[i + 2];
    arr[i + 2] = sin(theta) * arr[i + 1] + cos(theta) * arr[i + 2];
    arr[i + 1] = y;
  }
}

// Rotate buffer along Y axis
void Renderer3D::rotateY(int n, float* arr, float theta) {
  for (int i = 0; i < 3 * n; i += 3) {
    float x = cos(theta) * arr[i] + sin(theta) * arr[i + 2];
    arr[i + 2] = -sin(theta) * arr[i] + cos(theta) * arr[i + 2];
    arr[i] = x;
  }
}

// Rotate buffer along Z axis
void Renderer3D::rotateZ(int n, float* arr, float theta) {
  for (int i = 0; i < 3 * n; i += 3) {
    float x = cos(theta) * arr[i] - sin(theta) * arr[i + 1];
    arr[i + 1] = sin(theta) * arr[i] + cos(theta) * arr[i + 1];
    arr[i] = x;
  }
}

// Apply 2D projection
void Renderer3D::project(int n, float* arr) {
  for (int i = 0; i < 3 * n; i += 3) {
    arr[i] /= arr[i + 2] + 1;
    arr[i + 1] /= arr[i + 2] + 1;
  }
}
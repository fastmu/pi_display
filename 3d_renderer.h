#include <Arduino.h>
#include "TFT_eSPI.h"

class Renderer3D {
  public:
    static void translate(int n, float* arr, float x, float y, float z);
    static void rotateX(int n, float* arr, float theta);
    static void rotateY(int n, float* arr, float theta);
    static void rotateZ(int n, float* arr, float theta);
    static void project(int n, float* arr);
};

#include<cmath>

#define PI 3.1415927f

struct mat4x4{
    float elem[16]; 
}; 

struct vector3{
    float elem[3];
};

mat4x4 CreateMatrixFromTranslation(vector3 translation); 


mat4x4 CreateMatrixFromZRot(float angle); 

mat4x4 CreateMatrixFromPos_ZRot(vector3 translation, float angle); 

mat4x4 CreateLookAt(vector3 origin, vector3 target); 

mat4x4 CreatePerspectiveProjection(float FOVy, float aspectRatio, float nearPlane, float farPlane); 

float Dot(vector3 a, vector3 b); 

vector3 Normalize(vector3 v); 

vector3 Cross(vector3 a, vector3 b); 
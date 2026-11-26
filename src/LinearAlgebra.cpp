#include "LinearAlgebra.h"

mat4x4 CreateMatrixFromTranslation(vector3 translation){

    mat4x4 mat; 
mat.elem[0] = 1.0f; 
mat.elem[1] = 0.0f; 
mat.elem[2] = 0.0f; 
mat.elem[3] = 0.0f;

mat.elem[4] = 0.0f; 
mat.elem[5] = 1.0f; 
mat.elem[6] = 0.0f; 
mat.elem[7] = 0.0f; 

mat.elem[8] = 0.0f; 
mat.elem[9] = 0.0f; 
mat.elem[10] = 1.0f; 
mat.elem[11] = 0.0f; 

mat.elem[12] = translation.elem[0]; 
mat.elem[13] = translation.elem[1]; 
mat.elem[14] = translation.elem[2]; 
mat.elem[15] = 1.0f; 
 
return mat; 
}


mat4x4 CreateMatrixFromZRot(float angle){
mat4x4 mat; 

angle *= PI/180.0f; //conversion de degés en radians

float c = cosf(angle); 
float s = sinf(angle); 
mat.elem[0] = c; 
mat.elem[1] = s; 
mat.elem[2] = 0.0f; 
mat.elem[3] = 0.0f;

mat.elem[4] = -s; 
mat.elem[5] = c; 
mat.elem[6] = 0.0f; 
mat.elem[7] = 0.0f; 

mat.elem[8] = 0.0f; 
mat.elem[9] = 0.0f; 
mat.elem[10] = 1.0f; 
mat.elem[11] = 0.0f; 

mat.elem[12] = 0.0f; 
mat.elem[13] = 0.0f; 
mat.elem[14] = 0.0f; 
mat.elem[15] = 1.0f; 
 
return mat; 
}

mat4x4 CreateMatrixFromPos_ZRot(vector3 translation, float angle){
    mat4x4 mat; 

angle *= PI/180.0f; //conversion de degés en radians

float c = cosf(angle); 
float s = sinf(angle); 
mat.elem[0] = c; 
mat.elem[1] = s; 
mat.elem[2] = 0.0f; 
mat.elem[3] = 0.0f;

mat.elem[4] = -s; 
mat.elem[5] = c; 
mat.elem[6] = 0.0f; 
mat.elem[7] = 0.0f; 

mat.elem[8] = 0.0f; 
mat.elem[9] = 0.0f; 
mat.elem[10] = 1.0f; 
mat.elem[11] = 0.0f; 

mat.elem[12] = translation.elem[0]; 
mat.elem[13] = translation.elem[1]; 
mat.elem[14] = translation.elem[2]; 
mat.elem[15] = 1.0f; 
 
return mat; 
}


mat4x4 CreateLookAt(vector3 origin, vector3 target){
mat4x4 mat; 

vector3 globalUp = {0.0f,0.0f, 1.0f}; 
vector3 fwd = Normalize({target.elem[0]-origin.elem[0], target.elem[1]-origin.elem[1], target.elem[2]-origin.elem[2]}); 
vector3 right = Normalize(Cross(fwd, globalUp)); 
vector3 up = Normalize(Cross(right, fwd)); 

mat.elem[0] = right.elem[0]; 
mat.elem[1] = up.elem[0]; 
mat.elem[2] = -fwd.elem[0]; 
mat.elem[3] = 0.0f; 

mat.elem[4] = right.elem[1]; 
mat.elem[5] = up.elem[1]; 
mat.elem[6] = -fwd.elem[1]; 
mat.elem[7] = 0.0f; 

mat.elem[8] = right.elem[2]; 
mat.elem[9] = up.elem[2]; 
mat.elem[10] = -fwd.elem[2]; 
mat.elem[11] = 0.0f; 

mat.elem[12] = -Dot(right, origin); 
mat.elem[13] = -Dot(up, origin); 
mat.elem[14] = Dot(fwd, origin); 
mat.elem[15] = 1.0f; 

return mat; 
}


float Dot(vector3 a, vector3 b){ 

return a.elem[0]*b.elem[0]+a.elem[1]*b.elem[1]+ a.elem[2] * b.elem[2]; 
}

vector3 Normalize(vector3 v){
    vector3 r; 
     
    float distance = sqrtf(Dot(v,v)); //le dot(v,v) donne 1 pour un vecteur deja normalisé, et le carré de la distance pour les autres vecteurs
    
    r.elem[0]= v.elem[0]/distance; 
    r.elem[1]= v.elem[1]/distance; 
    r.elem[2]= v.elem[2]/distance; 
    return r; 
} 

vector3 Cross(vector3 a, vector3 b){
    vector3 r; 

    r.elem[0] = (a.elem[1]*b.elem[2])-(a.elem[2]*b.elem[1]);
    r.elem[1] = (a.elem[2]*b.elem[0])-(a.elem[0]*b.elem[2]);
    r.elem[2] = (a.elem[0]*b.elem[1])-(a.elem[1]*b.elem[0]);

    return r; 
}


mat4x4 CreatePerspectiveProjection(float FOVy, float aspectRatio, float nearPlane, float farPlane){
    mat4x4 mat; 

    FOVy *= PI/360; //conversion en radian + division de l'angle de FOV par 2
    float t =  tanf(FOVy); 
    float n = -nearPlane; // on a inversé Z dans le lookat, donc il faut l'inverser ici aussi
    float f = -farPlane; 

    for(int i =0; i<16;i++ )
    {
        mat.elem[i] = 0; 
    }

    mat.elem[0] = 1.0f/(aspectRatio*t); 
    mat.elem[5] = 1.0f/t; 
    mat.elem[10] = -(n+f)/(n-f); 
    mat.elem[11] = -1.0f; 
    mat.elem[14] = 2*n*f/(n-f); 

    return mat; 
}
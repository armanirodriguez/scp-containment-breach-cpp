#pragma once

constexpr float INFINITY_ = bbInfinity; // bbPow(999.0f, 99999.0f)
constexpr float NAN_ = bbNaN; // bbPow(-1.0f, 0.5f)

std::string Piece(std::string s, int entry, const std::string &char_ = " ");
std::string f2s(float n, int count);
int GenerateSeedNumber(const std::string &seed);
float Distance(float x1, float y1, float x2, float y2);
float CurveValue(float number, float old, float smooth);
float CurveAngle(float val, float old, float smooth);
float WrapAngle(float angle);
float GetAngle(float x1, float y1, float x2, float y2);
int CircleToLineSegIsect(float cx, float cy, float r, float l1x, float l1y, float l2x, float l2y);
float Min(float a, float b);
float Max(float a, float b);
float point_direction(float x1, float z1, float x2, float z2);
float point_distance(float x1, float z1, float x2, float z2);
float angleDist(float a0, float a1);
float Inverse(float number);
float Rnd_Array(float numb1, float numb2, float Array1, float Array2);
void MakeCollBox(int mesh);
void GetMeshExtents(int Mesh);
float EntityScaleX(int entity, int globl = 0);
float EntityScaleY(int entity, int globl = 0);
float EntityScaleZ(int entity, int globl = 0);
int RotateEntity90DegreeAngles(int entity);

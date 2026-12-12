#pragma once
#include "smol_math.h"

#define GRID_SIZE 16
#define MAX_TRIS (GRID_SIZE * GRID_SIZE * GRID_SIZE * 12)

struct Triangle {
	float3 p[3];
};

struct GridCell {
	float3 p[8];
	float val[8];
};

float3 InterpolateVertex(float isosurface, float3 p1, float3 p2, float val_p1, float val_p2);
int PolygoniseTriangle(GridCell gc, float isosurface, Triangle* triangle, int v0, int v1, int v2, int v3);
int Polygonise(GridCell gc, float isosurface, Triangle* triangles);
float3 GetNormal(const Triangle& t);
void GenerateMesh_Test(int resolution, float cell_size, float3 origin, float isosurface);
#pragma once
#include "smol_math.h"

struct Triangle {
	float3 p[3];
};

struct GridCell {
	float3 p[8];
	float val[8];
};

struct Vertex {
	float3 position;
	float3 normal;
	//float2 uv;
};

struct Mesh {
	Vertex* verts = nullptr;
	u32* indices = nullptr;

	u32 vertex_count = 0, index_count = 0;
};

typedef float (*SDF_Func)(float3 p);

float3 InterpolateVertex(float isosurface, const float3& p1, const float3& p2, float val_p1, float val_p2);
int PolygoniseTriangle(const GridCell& gc, float isosurface, Triangle* triangle, int v0, int v1, int v2, int v3);
int Polygonise(const GridCell& gc, float isosurface, Triangle* triangles);
float3 CalcNormal(const float3& p, SDF_Func sdf);
void GenerateMesh(int resolution, float cell_size, const float3& origin, SDF_Func sdf, Mesh* out_mesh);
void GeneratePlane(uint2 res, Mesh* out_plane);
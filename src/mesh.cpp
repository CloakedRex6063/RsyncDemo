#include "mesh.h"
#include "math.h"
#include "arena.h"

// Credits: https://paulbourke.org/geometry/polygonise/source1.c
//			https://paulbourke.org/geometry/polygonise/DavidToth.zip

static int g_tetrahedra[6][4] = {
    {0, 5, 1, 6},
    {0, 1, 2, 6},
    {0, 2, 3, 6},
    {0, 3, 7, 6},
    {0, 7, 4, 6},
    {0, 4, 5, 6}
};

static float3 g_corners[8] = {
	{0, 0, 0},
	{1, 0, 0},
	{1, 1, 0},
	{0, 1, 0},
	{0, 0, 1},
	{1, 0, 1},
	{1, 1, 1},
	{0, 1, 1}
};

// compression enhancing attempt of having two separate scratches for vertices and normals
static u8 g_verts_scratch[_AsMB(32)];
static Arena g_verts_arena = { .memory = g_verts_scratch, .capacity = sizeof(g_verts_scratch) };
static u8 g_norms_scratch[_AsMB(32)];
static Arena g_norms_arena = { .memory = g_norms_scratch, .capacity = sizeof(g_norms_scratch) };

float3 InterpolateVertex(float isosurface, float3 p1, float3 p2, float val_p1, float val_p2)
{
	float mu = 0.0f;
	float3 p = {0.0f};

	if(fabs(isosurface - val_p1) < 0.00001f) return p1;
	if(fabs(isosurface - val_p2) < 0.00001f) return p2;
	if(fabs(val_p1 - val_p2) < 0.00001f) return p1;

	// inverse interpolation
	mu = (isosurface - val_p1) / (val_p2 - val_p1);
	mu = clamp(mu, 0.0f, 1.0f);

	p.x = p1.x + mu * (p2.x - p1.x);
	p.y = p1.y + mu * (p2.y - p1.y);
	p.z = p1.z + mu * (p2.z - p1.z);

	return p;
}

int PolygoniseTriangle(GridCell gc, float isosurface, Triangle* triangle, int v0, int v1, int v2, int v3)
{
	int triangle_num = 0, triangle_idx = 0;

	if (gc.val[v0] < isosurface) triangle_idx |= 1;
	if (gc.val[v1] < isosurface) triangle_idx |= 2;
	if (gc.val[v2] < isosurface) triangle_idx |= 4;
	if (gc.val[v3] < isosurface) triangle_idx |= 8;

	switch (triangle_idx) {
	case 0x00:
	case 0x0F:
		break;
	case 0x0E:
	case 0x01:
		triangle[0].p[0] = InterpolateVertex(isosurface, gc.p[v0], gc.p[v1], gc.val[v0], gc.val[v1]);
		triangle[0].p[1] = InterpolateVertex(isosurface, gc.p[v0], gc.p[v2], gc.val[v0], gc.val[v2]);
		triangle[0].p[2] = InterpolateVertex(isosurface, gc.p[v0], gc.p[v3], gc.val[v0], gc.val[v3]);
		triangle_num++;
		break;
	case 0x0D:
	case 0x02:
		triangle[0].p[0] = InterpolateVertex(isosurface, gc.p[v1], gc.p[v0], gc.val[v1], gc.val[v0]);
		triangle[0].p[1] = InterpolateVertex(isosurface, gc.p[v1], gc.p[v3], gc.val[v1], gc.val[v3]);
		triangle[0].p[2] = InterpolateVertex(isosurface, gc.p[v1], gc.p[v2], gc.val[v1], gc.val[v2]);
		triangle_num++;
		break;
	case 0x0C:
	case 0x03:
		triangle[0].p[0] = InterpolateVertex(isosurface, gc.p[v0], gc.p[v3], gc.val[v0], gc.val[v3]);
		triangle[0].p[1] = InterpolateVertex(isosurface, gc.p[v0], gc.p[v2], gc.val[v0], gc.val[v2]);
		triangle[0].p[2] = InterpolateVertex(isosurface, gc.p[v1], gc.p[v3], gc.val[v1], gc.val[v3]);
		triangle_num++;
		triangle[1].p[0] = triangle[0].p[2];
		triangle[1].p[1] = InterpolateVertex(isosurface, gc.p[v1], gc.p[v2], gc.val[v1], gc.val[v2]);
		triangle[1].p[2] = triangle[0].p[1];
		triangle_num++;
		break;
	case 0x0B:
	case 0x04:
		triangle[0].p[0] = InterpolateVertex(isosurface, gc.p[v2], gc.p[v0], gc.val[v2], gc.val[v0]);
		triangle[0].p[1] = InterpolateVertex(isosurface, gc.p[v2], gc.p[v1], gc.val[v2], gc.val[v1]);
		triangle[0].p[2] = InterpolateVertex(isosurface, gc.p[v2], gc.p[v3], gc.val[v2], gc.val[v3]);
		triangle_num++;
		break;
	case 0x0A:
	case 0x05:
		triangle[0].p[0] = InterpolateVertex(isosurface, gc.p[v0], gc.p[v1], gc.val[v0], gc.val[v1]);
		triangle[0].p[1] = InterpolateVertex(isosurface, gc.p[v2], gc.p[v3], gc.val[v2], gc.val[v3]);
		triangle[0].p[2] = InterpolateVertex(isosurface, gc.p[v0], gc.p[v3], gc.val[v0], gc.val[v3]);
		triangle_num++;
		triangle[1].p[0] = triangle[0].p[0];
		triangle[1].p[1] = InterpolateVertex(isosurface, gc.p[v1], gc.p[v2], gc.val[v1], gc.val[v2]);
		triangle[1].p[2] = triangle[0].p[1];
		triangle_num++;
		break;
	case 0x09:
	case 0x06:
		triangle[0].p[0] = InterpolateVertex(isosurface, gc.p[v0], gc.p[v1], gc.val[v0], gc.val[v1]);
		triangle[0].p[1] = InterpolateVertex(isosurface, gc.p[v1], gc.p[v3], gc.val[v1], gc.val[v3]);
		triangle[0].p[2] = InterpolateVertex(isosurface, gc.p[v2], gc.p[v3], gc.val[v2], gc.val[v3]);
		triangle_num++;
		triangle[1].p[0] = triangle[0].p[0];
		triangle[1].p[1] = InterpolateVertex(isosurface, gc.p[v0], gc.p[v2], gc.val[v0], gc.val[v2]);
		triangle[1].p[2] = triangle[0].p[2];
		triangle_num++;
		break;
	case 0x07:
	case 0x08:
		triangle[0].p[0] = InterpolateVertex(isosurface, gc.p[v3], gc.p[v0], gc.val[v3], gc.val[v0]);
		triangle[0].p[1] = InterpolateVertex(isosurface, gc.p[v3], gc.p[v2], gc.val[v3], gc.val[v2]);
		triangle[0].p[2] = InterpolateVertex(isosurface, gc.p[v3], gc.p[v1], gc.val[v3], gc.val[v1]);
		triangle_num++;
		break;
	default: break;
	}

	return triangle_num;
}

int Polygonise(GridCell gc, float isosurface, Triangle* triangles) {
	int total = 0;

	for(int i = 0; i < 6; i++) {
		total += PolygoniseTriangle(gc, isosurface, triangles + total, g_tetrahedra[i][0], g_tetrahedra[i][1], g_tetrahedra[i][2], g_tetrahedra[i][3]);
	}

	return total;
}

// SMOL_TODO: this will produce one normal per triangle, so implement a gradient calculation based on the SDF instead (for smoother normals)
float3 GetNormal(const Triangle& t) {
	float3 u = t.p[1] - t.p[0];
	float3 v = t.p[2] - t.p[0];
	return normalize(cross(u,v));
}

static float sphere_sdf_test(float3 p) {
	return length(p) - 1.0f;
}

void GenerateMesh_Test(int resolution, float cell_size, float3 origin, float isosurface) {
	Arena_Reset(&g_verts_arena);
	Arena_Reset(&g_norms_arena);
	unsigned max_vertices = resolution * resolution * resolution * 36;
	float3* verts = (float3*)Arena_Alloc(&g_verts_arena, max_vertices * sizeof(float3));
	float3* norms = (float3*)Arena_Alloc(&g_norms_arena, max_vertices * sizeof(float3));

	if(!verts || !norms) return;

	unsigned vertex_count = 0;
	for(int x = 0; x < resolution; x++)
	for(int y = 0; y < resolution; y++)
	for(int z = 0; z < resolution; z++) {
		GridCell cell{};
		for(int i = 0; i < 8; i++) {
			cell.p[i] = origin + (float3(x,y,z) + g_corners[i]) * cell_size;
			cell.val[i] = sphere_sdf_test(cell.p[i]);
		}

		Triangle triangles[12]{};
		int count = Polygonise(cell, isosurface, triangles);
		for(int i = 0; i < count; i++) {
			float3 normal = GetNormal(triangles[i]);
			for(int j = 0; j < 3; j++) {
				verts[vertex_count] = triangles[i].p[j];
				norms[vertex_count] = normal;
				vertex_count++;
			}
		}
	}
	// upload verts and norms to GPU immediately from here... somehow!
}
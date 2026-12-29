#include "mesh.h"
#include "arena.h"
#ifdef _DEBUG
#include "stdio.h"
#include "float.h"
#include "common.h"
#endif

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

static u8 g_verts_scratch[_AsMB(64)];
static Arena g_verts_arena = { .memory = g_verts_scratch, .capacity = sizeof(g_verts_scratch) };
static u8 g_indices_scratch[_AsMB(32)];
static Arena g_indices_arena = { .memory = g_indices_scratch, .capacity = sizeof(g_indices_scratch) };

float3 InterpolateVertex(float isosurface, const float3& p1, const float3& p2, float val_p1, float val_p2)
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

int PolygoniseTriangle(const GridCell& gc, float isosurface, Triangle* triangle, int v0, int v1, int v2, int v3)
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

int Polygonise(const GridCell& gc, float isosurface, Triangle* triangles) {
	int total = 0;

	for(int i = 0; i < 6; i++) {
		total += PolygoniseTriangle(gc, isosurface, triangles + total, g_tetrahedra[i][0], g_tetrahedra[i][1], g_tetrahedra[i][2], g_tetrahedra[i][3]);
	}

	return total;
}

// https://iquilezles.org/articles/normalsSDF/
float3 CalcNormal(const float3& p, SDF_Func sdf) {
	static constexpr float h = 0.0001f;
	// sry i didnt implement swizzling for float2,3,4 :D
	static constexpr float3 k1 = {1.f, -1.f, -1.f};
	static constexpr float3 k2 = {-1.f, -1.f, 1.f};
	static constexpr float3 k3 = {-1.f, 1.f, -1.f};
	static constexpr float3 k4 = float3(1.f);
	return normalize(
		k1 * sdf(p + k1 * h) +
		k2 * sdf(p + k2 * h) +
		k3 * sdf(p + k3 * h) +
		k4 * sdf(p + k4 * h)
	);
}

void GenerateMesh(int resolution, float cell_size, const float3& origin, SDF_Func sdf, Mesh* out_mesh) {
	if(!out_mesh) return;

	Arena_Reset(&g_verts_arena);
	Arena_Reset(&g_indices_arena);
	//const u32 max_vertices = resolution * resolution * resolution * 6;
	out_mesh->verts = (Vertex*)Arena_Alloc(&g_verts_arena, 4096 * sizeof(Vertex));
	out_mesh->indices = (u32*)Arena_Alloc(&g_indices_arena, 4096 * sizeof(u32));

	if(!out_mesh->verts || !out_mesh->indices) return;

	u32 tri_count = 0, vertex_count = 0;
	for(int x = 0; x < resolution; x++)
	for(int y = 0; y < resolution; y++)
	for(int z = 0; z < resolution; z++) {
		GridCell cell{};
		for(int i = 0; i < 8; i++) {
			cell.p[i] = origin + (float3(x,y,z) + g_corners[i]) * cell_size;
			cell.val[i] = sdf(cell.p[i]);
		}

		Triangle triangles[12]{};
		int count = Polygonise(cell, 0.f, triangles);
		for(int i = 0; i < count; i++) {
			for(int j = 0; j < 3; j++) {
				out_mesh->verts[vertex_count].position = triangles[i].p[j];
				out_mesh->verts[vertex_count].normal = CalcNormal(triangles[i].p[j], sdf);
				out_mesh->indices[vertex_count] = vertex_count;
				vertex_count++;
			}
		}
	}
	out_mesh->vertex_count = vertex_count;
	out_mesh->index_count = vertex_count;
}

// https://stackoverflow.com/questions/5915753/generate-a-plane-with-triangle-strips
void GeneratePlane(uint2 res, Mesh* out_plane) {
	if(!out_plane) return;
	const int vtx_count = res.x * res.y;
	const int idx_count = 2 * res.x * (res.y - 1) + 2 * (res.y - 2);
	out_plane->vertex_count = vtx_count;
	out_plane->index_count = idx_count;
	out_plane->verts = (Vertex*)Arena_Alloc(&g_verts_arena, vtx_count * sizeof(Vertex));
	out_plane->indices = (u32*)Arena_Alloc(&g_verts_arena, idx_count * sizeof(u32));

	if(!out_plane->verts || !out_plane->indices) return;
	int i = 0;
	for(int row = 0; row < res.y; row++) {
		for(int col = 0; col < res.x; col++) {
			out_plane->verts[i++].position = float3((float)col, 0.f, (float)row);
		}
	}
	i = 0;
	for(int row = 0; row < res.y - 1; row++) {
		if(row % 2 == 0) { // even rows
			for(int col = 0; col < res.x; col++) {
				out_plane->indices[i++] = col + row * res.x;
				out_plane->indices[i++] = col + (row+1) * res.x;
			}
		} else {
			for(int col = res.x - 1; col >= 0; col--) {
				out_plane->indices[i++] = col + (row+1) * res.x;
				out_plane->indices[i++] = col + row * res.x;
			}
		}
		if(row < res.y - 2) {
			out_plane->indices[i++] = out_plane->indices[i - 1];
			const u32 first_col = ((row + 1) % 2 == 0) ? 0 : res.x - 1;
			out_plane->indices[i++] = first_col + (row + 1) * res.x;
		}
	}
}
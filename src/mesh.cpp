#include "mesh.h"
#include "math.h"

// Credits: https://paulbourke.org/geometry/polygonise/source1.c

static int g_tetrahedra[6][4] = {
    {0, 5, 1, 6},
    {0, 1, 2, 6},
    {0, 2, 3, 6},
    {0, 3, 7, 6},
    {0, 7, 4, 6},
    {0, 4, 5, 6}
};

float3 InterpolateVertex(float isosurface, float3 p1, float3 p2, float val_p1, float val_p2)
{
	float mu = 0.0f;
	float3 p = {0.0f};

	if(fabs(isosurface - val_p1) < 0.00001f) return p1;
	if(fabs(isosurface - val_p2) < 0.00001f) return p2;
	if(fabs(val_p1 - val_p2) < 0.00001f) return p1;

	// inverse interpolation
	mu = (isosurface - val_p1) / (val_p2 - val_p1);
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

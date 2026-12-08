#include "smol_math.h"

#include <math.h>

S_INL float rsqrtf(const float x) {
	return 1.0f / (float)sqrt(x);
}

S_INL float length(const float2& v) {
	return (float)sqrt(dot(v,v));
}

S_INL float length(const float3& v) {
	return (float)sqrt(dot(v,v));
}

S_INL float length(const float4& v) {
	return (float)sqrt(dot(v,v));
}
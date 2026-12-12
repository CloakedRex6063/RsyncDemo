#pragma once

// https://github.com/jbikker/tmpl8/blob/master/template/tmpl8math.h

#define S_INL __forceinline

using u8 = unsigned char;
using u16 = unsigned short;
using u32 = unsigned int;
using u64 = unsigned long long;
using f32 = float;
using f64 = double;

struct uint2 { 
	uint2() = default;
	uint2( const u32 a, const u32 b ) : x( a ), y( b ) {}
	uint2( const u32 a ) : x( a ), y( a ) {}
	u32 x, y; 
};

struct int2 { 
	int2() = default;
	int2( const int a, const int b ) : x( a ), y( b ) {}
	int2( const int a ) : x( a ), y( a ) {}
	int x, y; 
};

struct float2 { 
	constexpr float2() : x{0.0f}, y{0.0f}{}
	constexpr float2( const float a, const float b ) : x( a ), y( b ) {}
	constexpr float2( const float a ) : x( a ), y( a ) {}
	constexpr float2( const int2 a ) : x( (float)a.x ), y( (float)a.y ) {}
	float x, y; 
};

struct float4 { 
	constexpr float4() : x{0.0f}, y{0.0f}, z{0.0f}, w{0.0f} {}
	constexpr float4( const float a, const float b, const float c, const float d ) : x( a ), y( b ), z( c ), w( d ) {}
	constexpr float4( const float a ) : x( a ), y( a ), z( a ), w( a ) {}
	float x, y, z, w; 
};

struct float3 {
	constexpr float3() : x{0.0f}, y{0.0f}, z{0.0f} {}
	constexpr float3( const float a, const float b, const float c ) : x{ a }, y{ b }, z{ c } {}
	constexpr float3( const float a ) : x{ a }, y{ a }, z{ a } {}
	constexpr float3( const float4 a ) : x{ a.x }, y{ a.y }, z{ a.z } {}
	float2 xy() { return float2( x, y ); }
	float2 yz() { return float2( y, z ); }
	float x, y, z; 
};

struct matrix { 
	__declspec(align(64)) float cell[16] = { 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1 };
	
	float& operator[](const int idx) { return cell[idx]; }
	const float& operator[](const int idx) const { return cell[idx]; }
	float operator()(const int i, const int j) const { return cell[i*4+j]; }
	float& operator()(const int i, const int j) { return cell[i*4+j]; }
	
	matrix& operator+=(const matrix& a) {
		for(int i = 0; i < 16; i++) cell[i] += a.cell[i];
		return *this;
	}

	matrix& operator-=(const matrix& a) {
		for(int i = 0; i < 16; i++) cell[i] -= a.cell[i];
		return *this;
	}

	bool operator==(const matrix& m) {
		for(int i = 0; i < 16; i++) if(m.cell[i] != cell[i]) return false; return true;
	}

	float3 Translation() const { return float3(cell[3], cell[7], cell[11]); }
	constexpr static matrix Identity() { return matrix{}; }
};

// Int
// 2com
S_INL int2 operator+(const int2& a, const int2& b) {
	return { a.x + b.x, a.y + b.y };
}

S_INL int2 operator-(const int2& a, const int2& b) {
	return { a.x - b.x, a.y - b.y };
}

S_INL int2 operator*(const int2& a, const int2& b) {
	return { a.x * b.x, a.y * b.y };
}

S_INL int2 operator/(const int2& a, const int2& b) {
	return { a.x / b.x, a.y / b.y };
}

// Float
// 2com
S_INL float2 operator+(const float2& a, const float2& b) {
	return { a.x + b.x, a.y + b.y };
}

S_INL float2 operator-(const float2& a, const float2& b) {
	return { a.x - b.x, a.y - b.y };
}

S_INL float2 operator*(const float2& a, const float2& b) {
	return { a.x * b.x, a.y * b.y };
}

S_INL float2 operator/(const float2& a, const float2& b) {
	return { a.x / b.x, a.y / b.y };
}

// 3com
S_INL float3 operator+(const float3& a, const float3& b) {
	return { a.x + b.x, a.y + b.y, a.z + b.z };
}

S_INL float3 operator-(const float3& a, const float3& b) {
	return { a.x - b.x, a.y - b.y, a.z - b.z };
}

S_INL float3 operator*(const float3& a, const float3& b) {
	return { a.x * b.x, a.y * b.y, a.z * b.z };
}

S_INL float3 operator/(const float3& a, const float3& b) {
	return { a.x / b.x, a.y / b.y, a.z / b.z };
}

// 4com
S_INL float4 operator+(const float4& a, const float4& b) {
	return { a.x + b.x, a.y + b.y, a.z + b.z, a.w + b.w };
}

S_INL float4 operator-(const float4& a, const float4& b) {
	return { a.x - b.x, a.y - b.y, a.z - b.z, a.w - b.w };
}

S_INL float4 operator*(const float4& a, const float4& b) {
	return { a.x * b.x, a.y * b.y, a.z * b.z, a.w * b.w };
}

S_INL float4 operator/(const float4& a, const float4& b) {
	return { a.x / b.x, a.y / b.y, a.z / b.z, a.w / b.w };
}

// Matrix
S_INL matrix operator*(const matrix& a, const matrix& b) {
	matrix r;
	for (u32 i = 0; i < 16; i += 4)
		for (u32 j = 0; j < 4; ++j)
		{
			r[i + j] =
				(a.cell[i + 0] * b.cell[j + 0]) +
				(a.cell[i + 1] * b.cell[j + 4]) +
				(a.cell[i + 2] * b.cell[j + 8]) +
				(a.cell[i + 3] * b.cell[j + 12]);
		}
	return r;
}

S_INL matrix operator*(const matrix& a, const float s) {
	matrix r;
	for(u32 i = 0; i < 16; i += 4) r.cell[i] = a.cell[i] * s;
	return r;
}

S_INL matrix operator*(const float s, const matrix& a) {
	matrix r;
	for(u32 i = 0; i < 16; i++) r.cell[i] = a.cell[i] * s;
	return r;
}

S_INL matrix operator+(const matrix& a, const matrix& b) {
	matrix r;
	for(u32 i = 0; i < 16; i += 4) r.cell[i] = a.cell[i] + b.cell[i];
	return r;
}

S_INL bool operator==(const matrix& a, const matrix& b) {
	for(u32 i = 0; i < 16; i++) if(a.cell[i] != b.cell[i]) return false;
	return true;
}

S_INL bool operator!=(const matrix& a, const matrix& b) {
	return !(a==b);
}

S_INL float4 operator*(const matrix& a, const float4& b) {
	return float4(a.cell[0] * b.x + a.cell[1] * b.y + a.cell[2] * b.z + a.cell[3] * b.w,
		a.cell[4] * b.x + a.cell[5] * b.y + a.cell[6] * b.z + a.cell[7] * b.w,
		a.cell[8] * b.x + a.cell[9] * b.y + a.cell[10] * b.z + a.cell[11] * b.w,
		a.cell[12] * b.x + a.cell[13] * b.y + a.cell[14] * b.z + a.cell[15] * b.w);
}

S_INL float4 operator*(const float4& b, const matrix& a) {
	return float4(a.cell[0] * b.x + a.cell[1] * b.y + a.cell[2] * b.z + a.cell[3] * b.w,
		a.cell[4] * b.x + a.cell[5] * b.y + a.cell[6] * b.z + a.cell[7] * b.w,
		a.cell[8] * b.x + a.cell[9] * b.y + a.cell[10] * b.z + a.cell[11] * b.w,
		a.cell[12] * b.x + a.cell[13] * b.y + a.cell[14] * b.z + a.cell[15] * b.w);
}

S_INL float fabs(float f) { return f < 0 ? -f : f; }
S_INL float minf( const float a, const float b ) { return a < b ? a : b; }
S_INL float maxf( const float a, const float b ) { return a > b ? a : b; }
S_INL float rsqrtf(const float x);
S_INL float dot(const float2& a, const float2& b) { return a.x * b.x + a.y * b.y; }
S_INL float dot(const float3& a, const float3& b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
S_INL float dot(const float4& a, const float4& b) { return a.x * b.x + a.y * b.y + a.z * b.z + a.w * b.w; }
S_INL float sqr_length(const float2& v) { return dot(v,v); }
S_INL float sqr_length(const float3& v) { return dot(v,v); }
S_INL float sqr_length(const float4& v) { return dot(v,v); }
S_INL float length(const float2& v);
S_INL float length(const float3& v);
S_INL float length(const float4& v);
S_INL float2 normalize(const float2& v) { return v * rsqrtf(dot(v,v)); }
S_INL float3 normalize(const float3& v) { return v * rsqrtf(dot(v,v)); }
S_INL float4 normalize(const float4& v) { return v * rsqrtf(dot(v,v)); }
S_INL float3 reflect(const float3& i, const float3& n) { return i - 2.0f * n * dot(n,i); }
S_INL float3 cross(const float3& a, const float3& b) { return { a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x }; }
S_INL float clamp(float f, float a, float b) { return maxf(a, minf(f, b)); }
S_INL float2 clamp(const float2& v, float a, float b) { return { clamp(v.x,a,b), clamp(v.y, a, b) }; }
S_INL float2 clamp(const float2& v, const float2& a, const float2& b) { return { clamp(v.x, a.x, b.x), clamp(v.y, a.y, b.y) }; }
S_INL float3 clamp(const float3& v, float a, float b) { return { clamp(v.x,a,b), clamp(v.y, a, b), clamp(v.z, a, b) }; }
S_INL float3 clamp(const float3& v, const float3& a, const float3& b) { return { clamp(v.x, a.x, b.x), clamp(v.y, a.y, b.y), clamp(v.z, a.z, b.z) }; }
S_INL float lerp(const float a, const float b, const float t) { return a + t * (b-a); }
inline float2 lerp( const float2& a, const float2& b, float t ) { return a + t * (b - a); }
inline float3 lerp( const float3& a, const float3& b, float t ) { return a + t * (b - a); }
inline float4 lerp( const float4& a, const float4& b, float t ) { return a + t * (b - a); }
inline float smoothstep( const float a, const float b, const float x )
{
	const float y = clamp( (x - a) / (b - a), 0.0f, 1.0f );
	return (y * y * (3.0f - (2.0f * y)));
}
inline float2 smoothstep( const float2 a, const float2 b, const float2 x )
{
	const float2 y = clamp( (x - a) / (b - a), 0.0f, 1.0f );
	return (y * y * float2(3.0f) - float2(2.0f) * y);
}
inline float3 smoothstep( const float3 a, const float3 b, const float3 x )
{
	const float3 y = clamp( (x - a) / (b - a), 0.0f, 1.0f );
	return (y * y * (float3(3.0f) - (float3(2.0f) * y)));
}

#define _AsKB(x) ( x * 1024 )
#define _AsMB(x) ( x * 1024 * 1024 )
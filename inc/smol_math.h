#pragma once

// https://github.com/jbikker/tmpl8/blob/master/template/tmpl8math.h

#define S_INL __forceinline

using u8 = unsigned char;
using u16 = unsigned short;
using u32 = unsigned int;
using uint = u32;
using u64 = unsigned long long;
using f32 = float;
using f64 = double;

struct uint2 { 
	uint2() = default;
	constexpr uint2( const u32 a, const u32 b ) : x( a ), y( b ) {}
	constexpr uint2( const u32 a ) : x( a ), y( a ) {}
	u32 x, y; 
};

struct int2 { 
	int2() = default;
	constexpr int2( const int a, const int b ) : x( a ), y( b ) {}
	constexpr int2( const int a ) : x( a ), y( a ) {}
	int x, y; 
};

struct uint3 { 
	uint3() = default;
	constexpr uint3( const u32 a, const u32 b, const u32 c ) : x( a ), y( b ), z( c ) {}
	constexpr uint3( const u32 a ) : x( a ), y( a ), z ( a ) {}
	u32 x, y, z; 
};

struct float2 { 
	constexpr float2() : x{0.0f}, y{0.0f}{}
	constexpr float2( const float a, const float b ) : x( a ), y( b ) {}
	constexpr float2( const float a ) : x( a ), y( a ) {}
	constexpr float2( const int2 a ) : x( (float)a.x ), y( (float)a.y ) {}
	float2 xx() { return float2(x, x); }
	float2 yy() { return float2(y, y); }

	float x, y; 
};

struct float4 { 
	constexpr float4() : x{0.0f}, y{0.0f}, z{0.0f}, w{0.0f} {}
	constexpr float4( const float a, const float b, const float c, const float d ) : x( a ), y( b ), z( c ), w( d ) {}
	constexpr float4( const float a ) : x( a ), y( a ), z( a ), w( a ) {}
	float2 xx() { return float2(x, x); }
	float2 yy() { return float2(y, y); }
	float2 xy() { return float2( x, y ); }
	float2 yz() { return float2( y, z ); }

	float x, y, z, w; 
};

struct float3 {
	constexpr float3() : x{0.0f}, y{0.0f}, z{0.0f} {}
	constexpr float3( const float a, const float b, const float c ) : x{ a }, y{ b }, z{ c } {}
	constexpr float3( const float a ) : x{ a }, y{ a }, z{ a } {}
	constexpr float3(const float2 a, const float b) : x{a.x}, y{a.y}, z{b} {}
	constexpr float3( const float4 a ) : x{ a.x }, y{ a.y }, z{ a.z } {}
	float2 xx() { return float2(x, x); }
	float2 yy() { return float2(y, y); }
	float2 xy() { return float2( x, y ); }
	float2 yz() { return float2( y, z ); }

	float x, y, z; 
};

// Matrices
// https://github.com/ConspiracyHu/apEx-public/blob/main/Bedrock/BaseLib/

class float2x2
{
	union
	{
		struct
		{
			f32 _11, _12;
			f32 _21, _22;
		};
		f32 m[ 2 ][ 2 ];
	};

public:

	float2x2() = default;
	float2x2( const f32 *f );
	float2x2( const float2x2 &mx );
	float2x2( f32 f11, f32 f12,
	          f32 f21, f32 f22 );

	f32 &operator() ( u32 Row, u32 Col );
	f32 operator() ( u32 Row, u32 Col ) const;
	operator f32*( );
	operator const f32*( ) const;

	float2x2 &operator*= ( const float2x2 &mat );
	float2x2 &operator+= ( const float2x2 &mat );
	float2x2 &operator-= ( const float2x2 &mat );
	float2x2 &operator*= ( const f32 f );
	float2x2 &operator/= ( const f32 f );
	float2x2 operator+ () const;
	float2x2 operator- () const;
	float2x2 operator *( const float2x2& mat ) const;
	float2x2 operator +( const float2x2& mat ) const;
	float2x2 operator -( const float2x2& mat ) const;
	float2x2 operator *( const f32 f ) const;
	float2x2 operator /( const f32 f ) const;
	friend float2x2 operator *( const f32 f, const float2x2& mat );
	bool operator ==( const float2x2& mat ) const;
	bool operator !=( const float2x2& mat ) const;

	void Transpose();
	float2x2 Transposed() const;
	float2x2 &SetIdentity();
	float2 Apply( const float2 &v ) const;
	void Invert();
	float2x2 Inverted() const;
};

class float3x3
{
	union
	{
		struct
		{
			f32 _11, _12, _13;
			f32 _21, _22, _23;
			f32 _31, _32, _33;
		};
		f32 m[ 3 ][ 3 ];
	};

public:

	float3x3() = default;
	float3x3( const f32 *f );
	float3x3( const float3x3 &mx );
	float3x3( f32 f11, f32 f12, f32 f13,
	          f32 f21, f32 f22, f32 f23,
	          f32 f31, f32 f32_, f32 f33 );

	f32 &operator() ( u32 Row, u32 Col );
	f32 operator() ( u32 Row, u32 Col ) const;
	operator f32*( );
	operator const f32*( ) const;
	float3x3 &operator*= ( const float3x3 &mat );
	float3x3 &operator+= ( const float3x3 &mat );
	float3x3 &operator-= ( const float3x3 &mat );
	float3x3 &operator*= ( const f32 f );
	float3x3 &operator/= ( const f32 f );
	float3x3 operator+ () const;
	float3x3 operator- () const;
	float3x3 operator *( const float3x3& mat ) const;
	float3x3 operator +( const float3x3& mat ) const;
	float3x3 operator -( const float3x3& mat ) const;
	float3x3 operator *( const f32 f ) const;
	float3x3 operator /( const f32 f ) const;
	friend float3x3 operator *( const f32 f, const float3x3& mat );
	bool operator ==( const float3x3& mat ) const;
	bool operator !=( const float3x3& mat ) const;
	void Transpose();
	float3x3 Transposed() const;
	float3x3 &SetIdentity();
	float3 Apply( const float3 &v ) const;
};

class float4x4
{
	union
	{
		struct
		{
			f32 _11, _12, _13, _14;
			f32 _21, _22, _23, _24;
			f32 _31, _32, _33, _34;
			f32 _41, _42, _43, _44;
		};
		f32 m[ 4 ][ 4 ];
	};

public:

	float4x4() = default;
	float4x4( const f32 *f );
	float4x4( const float4x4 &mx );
	float4x4( f32 f11, f32 f12, f32 f13, f32 f14,
	          f32 f21, f32 f22, f32 f23, f32 f24,
	          f32 f31, f32 f32_, f32 f33, f32 f34,
	          f32 f41, f32 f42, f32 f43, f32 f44 );

	f32 &operator() ( u32 Row, u32 Col );
	f32 operator() ( u32 Row, u32 Col ) const;
	operator f32*( );
	operator const f32*( ) const;
	float4 Row( int x ) const;
	float4 Col( int x ) const;
	float4x4 &operator*= ( const float4x4 &mat );
	float4x4 &operator+= ( const float4x4 &mat );
	float4x4 &operator-= ( const float4x4 &mat );
	float4x4 &operator*= ( const f32 f );
	float4x4 &operator/= ( const f32 f );
	float4x4 operator+ () const;
	float4x4 operator- () const;
	float4x4 operator *( const float4x4& mat ) const;
	float4x4 operator +( const float4x4& mat ) const;
	float4x4 operator -( const float4x4& mat ) const;
	float4x4 operator *( const f32 f ) const;
	float4x4 operator /( const f32 f ) const;
	friend float4x4 operator *( const f32 f, const float4x4& mat );
	bool operator ==( const float4x4& mat ) const;
	bool operator !=( const float4x4& mat ) const;
	void Transpose();
	float4x4 Transposed() const;
	float4x4 &SetIdentity();
	float4 Apply( const float3 &v ) const;
	float4 Apply( const float4 &v ) const;
	f32 Determinant() const;
	void Invert();
	float4x4 Inverted() const;
	void SetLookAtLH( const float3 &Eye, const float3 &Target, const float3 &Up );
	void SetLookAtRH( const float3 &Eye, const float3 &Target, const float3 &Up );
	void SetOrthoLH( const f32 w, const f32 h, const f32 zn, const f32 zf );
	void SetOrthoRH( const f32 w, const f32 h, const f32 zn, const f32 zf );
	void SetPerspectiveFovRH( const f32 fovy, const f32 aspect, const f32 zn, const f32 zf );
	static float4x4 Translation( const float3 &v );
	static float4x4 Scaling( const float3 &v );
	float3 GetTranslation() const;
	float3 GetScaling() const;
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

// TODO: fmod3
float3 floor3(const float3& v);
float3 fmod3(const float3& v, float y);
S_INL float3 fade(float3 t) { return t*t*t*(t*(t*6.f-15.f)+10.f); }
S_INL float frac(float f) { return f - (long)f; }
S_INL float3 frac(const float3& v) { return {frac(v.x), frac(v.y), frac(v.z)}; }
S_INL float fabs(float f) { return f < 0 ? -f : f; }
S_INL float minf( const float a, const float b ) { return a < b ? a : b; }
S_INL float maxf( const float a, const float b ) { return a > b ? a : b; }
float sqrt_float(const float x);
float rsqrtf(const float x);
S_INL float dot(const float2& a, const float2& b) { return a.x * b.x + a.y * b.y; }
S_INL float dot(const float3& a, const float3& b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
S_INL float dot(const float4& a, const float4& b) { return a.x * b.x + a.y * b.y + a.z * b.z + a.w * b.w; }
S_INL float sqr_length(const float2& v) { return dot(v,v); }
S_INL float sqr_length(const float3& v) { return dot(v,v); }
S_INL float sqr_length(const float4& v) { return dot(v,v); }
float length(const float2& v);
float length(const float3& v);
float length(const float4& v);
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
S_INL float2 lerp( const float2& a, const float2& b, float t ) { return a + t * (b - a); }
S_INL float3 lerp( const float3& a, const float3& b, float t ) { return a + t * (b - a); }
S_INL float4 lerp( const float4& a, const float4& b, float t ) { return a + t * (b - a); }
S_INL float remap(float v, float oMin, float oMax, float nMin, float nMax) {
	return nMin+((v-oMin)/(oMax-oMin)*(nMax-nMin));
}
S_INL float smoothstep( const float a, const float b, const float x )
{
	const float y = clamp( (x - a) / (b - a), 0.0f, 1.0f );
	return (y * y * (3.0f - (2.0f * y)));
}
S_INL float2 smoothstep( const float2 a, const float2 b, const float2 x )
{
	const float2 y = clamp( (x - a) / (b - a), 0.0f, 1.0f );
	return (y * y * float2(3.0f) - float2(2.0f) * y);
}
S_INL float3 smoothstep( const float3 a, const float3 b, const float3 x )
{
	const float3 y = clamp( (x - a) / (b - a), 0.0f, 1.0f );
	return (y * y * (float3(3.0f) - (float3(2.0f) * y)));
}

#define _AsKB(x) ( x * 1024 )
#define _AsMB(x) ( x * 1024 * 1024 )

static constexpr float g_PI = 3.141592654f;
static constexpr float g_2PI = 6.283185307f;
static constexpr float g_1DIVPI = 0.318309886f;
static constexpr float g_1DIV2PI = 0.159154943f;
static constexpr float g_PIDIV2 = 1.570796327f;
static constexpr float g_PIDIV4 = 0.785398163f;
static constexpr float4 g_IdentityR0 = { 1.0f, 0.0f, 0.0f, 0.0f };
static constexpr float4 g_IdentityR1 = { 0.0f, 1.0f, 0.0f, 0.0f };
static constexpr float4 g_IdentityR2 = { 0.0f, 0.0f, 1.0f, 0.0f };
static constexpr float4 g_IdentityR3 = { 0.0f, 0.0f, 0.0f, 1.0f };

// These funcs are from DirectXMath
u16 ConvertFloatToHalf(float v);
S_INL constexpr float ConvertToRadians(float fDegrees) noexcept { return fDegrees * (g_PI / 180.0f); }
S_INL constexpr float ConvertToDegrees(float fRadians) noexcept { return fRadians * (180.0f / g_PI); }

// cam
struct Camera final {
    float3 Position{ 0.f, 10.f, 150.f };
    static constexpr float Aspect{ 1920.f / 1080.f };  // calculate from screen res!!!!!!!!
    float Yaw{ 0.0f };                // radians
    float Pitch{ 0.0f };              // radians
    float Fov{ g_PIDIV4 };           // equals XMConvertToRadians( 45.0f )
    static constexpr float NearZ{ 0.1f };
    static constexpr float FarZ{ 1000.0f };
    static constexpr float PitchLimit{ g_PIDIV2 - ConvertToRadians( 0.5f ) };

    void ClampPitch() {
        Pitch = maxf( -PitchLimit, minf( Pitch, PitchLimit ) );
    }

    [[nodiscard]] float3 GetForward() const;

    [[nodiscard]] float3 GetRight() const {
        return normalize( cross( GetForward(), g_IdentityR1 ) );
    }

    [[nodiscard]] float3 GetUp() const{
        return cross( GetForward(), GetRight() );
    }

    [[nodiscard]] float4x4 GetViewMatrix() const {
		float4x4 m;
		m.SetIdentity();
		m.SetLookAtRH(Position, Position + GetForward(), g_IdentityR1);
        return m;
    }

    [[nodiscard]] float4x4 GetProjectionMatrix() const {
		float4x4 m;
		m.SetIdentity();
		m.SetPerspectiveFovRH(Fov, Aspect, NearZ, FarZ);
		return m;
    }

    void Move( float dForward, float dRight, float dUp, float speed ) {
        float3 delta = GetForward() * dForward;
        delta = delta + GetRight() * dRight;
        delta = delta + g_IdentityR1 * dUp;
        delta = normalize( delta ) * speed;
        Position = Position + delta;
    }

    void Rotate( float dYaw, float dPitch ) {
        Yaw += dYaw;
        Pitch += dPitch;
        ClampPitch();
    }
};

S_INL float saturate(float v) {
	return clamp(v, 0.f, 1.f);
}
// stuff for the cloud rendering
// from: https://github.com/sebh/TileableVolumeNoise/blob/master/TileableVolumeNoise.cpp
float hash(float n);
float noise(const float3& x);
float worley_noise(const float3& p, float cell_count);
float perlin_tile(const float3& p, float freq);
float perlin_noise(const float3& p_in, float freq, int octave_count);
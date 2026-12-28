#line 1 "C:/Users/stain/RsyncDemo/src/main.cpp"

#line 1 "C:/Users/stain/RsyncDemo/inc/smol_math.h"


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
    float3 Position{ 0.f, 1.f, 100.f };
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
#line 3 "C:/Users/stain/RsyncDemo/src/main.cpp"
#line 1 "C:/Users/stain/RsyncDemo/inc/render.h"

#line 1 "C:/Users/stain/RsyncDemo/inc/lean_windows.h"

#ifndef _DEBUG
#define NOSYSMETRICS
#define NOMENUS
#define NOATOM
#define NOCLIPBOARD
#define NOMB
#define NOMEMMGR
#define NOMETAFILE
#define NOMINMAX
#define NOOPENFILE
#define NOSCROLL
#define NOSERVICE
#define NOTEXTMETRIC
#define NOWH
#define NOCOMM
#define NOKANJI
#define NOHELP
#define NOPROFILER
#define NODEFERWINDOWPOS
#define NOMCX
#endif
#define WIN32_LEAN_AND_MEAN
#include "windows.h"
#line 3 "C:/Users/stain/RsyncDemo/inc/render.h"
#include "d3d11.h"
#include "d3dcompiler.h"
#line 6 "C:/Users/stain/RsyncDemo/inc/render.h"
#if _DEBUG
#include "stdio.h"
#endif

namespace TCC
{
	enum class BufferType : u32 {
		Index = 0,
		Vertex,
		Constant,
		Indirect,
		Structured,
	};

	template <auto& device, auto& buffer, BufferType type>
	void CreateBuffer(size_t size, const void* data = nullptr, uint stride = 0) {
		u32 bind_flags, cpu_access_flags = 0, misc_flags = 0;
		D3D11_USAGE usage;
	
		D3D11_SUBRESOURCE_DATA buffer_data = {};

		switch(type) {
		case BufferType::Index: {
			usage = D3D11_USAGE_IMMUTABLE;
			bind_flags = D3D11_BIND_INDEX_BUFFER;
		} break;
		case BufferType::Vertex: {
			usage = D3D11_USAGE_IMMUTABLE;
			bind_flags = D3D11_BIND_VERTEX_BUFFER;
		} break;
		case BufferType::Constant: {
			usage = D3D11_USAGE_DYNAMIC;
			bind_flags = D3D11_BIND_CONSTANT_BUFFER;
			cpu_access_flags = D3D11_CPU_ACCESS_WRITE;
		} break;
		case BufferType::Indirect: {
			usage = D3D11_USAGE_DEFAULT;
			bind_flags = D3D11_BIND_UNORDERED_ACCESS;
			misc_flags = D3D11_RESOURCE_MISC_DRAWINDIRECT_ARGS;
		} break;
		case BufferType::Structured: {
			usage = D3D11_USAGE_DEFAULT;
			bind_flags = D3D11_BIND_SHADER_RESOURCE | D3D11_BIND_UNORDERED_ACCESS;
			misc_flags = D3D11_RESOURCE_MISC_BUFFER_STRUCTURED;
		} break;
		default: break;
		}

		buffer_data.pSysMem = data;

		D3D11_BUFFER_DESC buffer_desc = {
			.ByteWidth = (UINT)size,
			.Usage = usage,
			.BindFlags = bind_flags,
			.CPUAccessFlags = cpu_access_flags,
			.MiscFlags = misc_flags,
			.StructureByteStride = stride,
		};

		device->CreateBuffer(&buffer_desc, data != nullptr ? &buffer_data : nullptr, &buffer);
	}

	template<auto& device, auto& context, auto& swapchain>
	void InitDevice()
	{
		static DXGI_SWAP_CHAIN_DESC swapchain_desc =
		{
			.BufferDesc = {.Width = 1920, .Height = 1080, .Format = DXGI_FORMAT_R8G8B8A8_UNORM },
			.SampleDesc = {.Count = 1 },
			.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT | DXGI_USAGE_UNORDERED_ACCESS,
			.BufferCount = 1,
			.Windowed = TRUE,
			.SwapEffect = DXGI_SWAP_EFFECT_DISCARD,
		};
		swapchain_desc.OutputWindow = CreateWindowExA(0, (LPCSTR)0xC018, 0, WS_POPUP | WS_VISIBLE | WS_MAXIMIZE, 0, 0, 0, 0, 0, 0, 0, 0);
		uint flags = 0;
		#ifdef _DEBUG
		flags = D3D11_CREATE_DEVICE_DEBUG;
		#endif
		D3D11CreateDeviceAndSwapChain(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, flags, 0, 0, D3D11_SDK_VERSION, &swapchain_desc, &swapchain, &device, nullptr, &context);
	}

	template<auto& device, auto& texture, auto& dsv, auto& srv, unsigned width, unsigned height>
	void CreateDepthBuffer()
	{
		static D3D11_TEXTURE2D_DESC depth_desc
		{
			.Width = width,
			.Height = height,
			.MipLevels = 1,
			.ArraySize = 1,
			.Format = DXGI_FORMAT_R32_TYPELESS,
			.SampleDesc = {1, 0},
			.Usage = D3D11_USAGE_DEFAULT,
			.BindFlags = D3D11_BIND_DEPTH_STENCIL | D3D11_BIND_SHADER_RESOURCE,
		};
		device->CreateTexture2D(&depth_desc, nullptr, &texture);
		static D3D11_DEPTH_STENCIL_VIEW_DESC dsv_desc{};
		dsv_desc.Format = DXGI_FORMAT_D32_FLOAT;
		dsv_desc.ViewDimension = D3D11_DSV_DIMENSION_TEXTURE2D;
		device->CreateDepthStencilView(texture, &dsv_desc, &dsv);
		static D3D11_SHADER_RESOURCE_VIEW_DESC srv_desc{};
		srv_desc.Format = DXGI_FORMAT_R32_FLOAT;
		srv_desc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D;
		srv_desc.Texture2D.MipLevels = 1;
		device->CreateShaderResourceView(texture, &srv_desc, &srv);
	}

	template<auto& device, auto& shader, auto& src, const D3D_SHADER_MACRO* macros = nullptr>
	void CreateComputeShader()
	{
	    ID3DBlob* blob;
#ifndef _DEBUG
	    D3DCompile(src, sizeof(src) - 1, nullptr, macros, nullptr, "cs_main", "cs_5_0", 0, 0, &blob, nullptr);
	    device->CreateComputeShader(blob->GetBufferPointer(), blob->GetBufferSize(), nullptr, &shader);
#else
    ID3DBlob* e = nullptr;
    HRESULT hr = D3DCompile(src, sizeof(src) - 1, nullptr, macros, nullptr, "cs_main", "cs_5_0", D3D10_SHADER_DEBUG, 0u, &blob, &e);
    if (FAILED(hr)) {
        char message[4096];
        sprintf(message, "unknown compiler error");
        if (e != NULL) sprintf(message, "%s", (char*)e->GetBufferPointer());
        MessageBoxA(nullptr, message, "Shader Error", MB_OK);
    }
    else {
        device->CreateComputeShader((DWORD*)blob->GetBufferPointer(), blob->GetBufferSize(), nullptr, &shader);
    }
    if (e) e->Release();
#endif
	}

	template<auto& device, auto& input_layout, auto& shader, auto& src, bool quad = false>
	void CreateVertexShader()
	{
		ID3DBlob* blob;
		D3DCompile(src, sizeof(src) - 1, nullptr, nullptr, nullptr, "vs_main", "vs_5_0", 0, 0, &blob, nullptr);
		device->CreateVertexShader(blob->GetBufferPointer(), blob->GetBufferSize(), nullptr, &shader);
		static D3D11_INPUT_ELEMENT_DESC desc[] = {
			{
				"POS", 0,
				DXGI_FORMAT_R32G32B32_FLOAT,
				0, 0,
				D3D11_INPUT_PER_VERTEX_DATA, 0
			},
			{
				"NRM", 0,
				DXGI_FORMAT_R32G32B32_FLOAT,
				0, 12,
				D3D11_INPUT_PER_VERTEX_DATA, 0
			}
		};
		static D3D11_INPUT_ELEMENT_DESC quad_desc[] = {
			{
				"POS", 0,
				DXGI_FORMAT_R32G32_FLOAT,
				0, 0,
				D3D11_INPUT_PER_VERTEX_DATA, 0
			},
			{
				"TEX", 0,
				DXGI_FORMAT_R32G32_FLOAT,
				0, 8,
				D3D11_INPUT_PER_VERTEX_DATA, 0
			}
		};
		device->CreateInputLayout(!quad ? desc : quad_desc, ARRAYSIZE(!quad ? desc : quad_desc), blob->GetBufferPointer(), blob->GetBufferSize(), &input_layout);
	}

	template<auto& device, auto& shader, auto& src>
	void CreateVertexShader(const D3D_SHADER_MACRO* macros = nullptr)
	{
		ID3DBlob* blob;
		D3DCompile(src, sizeof(src) - 1, nullptr, macros, nullptr, "vs_main", "vs_5_0", 0, 0, &blob, nullptr);
		device->CreateVertexShader(blob->GetBufferPointer(), blob->GetBufferSize(), nullptr, &shader);
	}

	template<auto& device, auto& shader, auto& src>
	void CreatePixelShader()
	{
		ID3DBlob* blob;
		D3DCompile(src, sizeof(src) - 1, nullptr, nullptr, nullptr, "ps_main", "ps_5_0", 0, 0, &blob, nullptr);
		device->CreatePixelShader(blob->GetBufferPointer(), blob->GetBufferSize(), nullptr, &shader);
	}

	template<auto& context, auto& buffer, typename T>
	void UpdateConstantBuffer(const T& data)
	{
		static D3D11_MAPPED_SUBRESOURCE constant_subresource{};
		if (SUCCEEDED(context->Map(buffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &constant_subresource)))
		{
			memcpy(constant_subresource.pData, &data, sizeof(T));
			context->Unmap(buffer, 0);
		}
	}

	template<auto& device, auto& rasterizer_state>
	void CreateRasterizerState() {
		D3D11_RASTERIZER_DESC rsd = {};
		rsd.AntialiasedLineEnable = false;
		rsd.DepthBias = 0;
		rsd.DepthBiasClamp = 0.f;
		rsd.DepthClipEnable = true;
		rsd.FrontCounterClockwise = true;
		rsd.MultisampleEnable = false;
		rsd.ScissorEnable = false;
		rsd.SlopeScaledDepthBias = 0.f;
		rsd.FillMode = D3D11_FILL_SOLID;
		rsd.CullMode = D3D11_CULL_NONE;
		device->CreateRasterizerState(&rsd, &rasterizer_state);
	}

	template<auto& device, auto& depth_stencil_state>
	void CreateDepthStencilState() {
		D3D11_DEPTH_STENCIL_DESC desc = {};
		desc.DepthEnable = TRUE;
		desc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ALL;
		desc.DepthFunc = D3D11_COMPARISON_LESS;
		device->CreateDepthStencilState(&desc, &depth_stencil_state);
	}

	template<auto& device, auto& texture2d>
	void CreateTexture2D(const int2& res, DXGI_FORMAT format, const void* texture_data = nullptr) {
		D3D11_TEXTURE2D_DESC desc
		{
			.Width = (u32)res.x,
			.Height = (u32)res.y,
			.MipLevels = 1,
			.ArraySize = 1,
			.Format = format,
			.SampleDesc = {1, 0},
			.Usage = D3D11_USAGE_DEFAULT,
			.BindFlags = D3D11_BIND_UNORDERED_ACCESS | D3D11_BIND_SHADER_RESOURCE,
		};
		D3D11_SUBRESOURCE_DATA subresource;
		subresource.SysMemPitch = format == DXGI_FORMAT_R16G16B16A16_FLOAT ? res.x * 8 : res.x * 4;
		subresource.pSysMem = texture_data;

		device->CreateTexture2D(&desc, texture_data ? &subresource : nullptr, &texture2d);
	}

	template<auto& device, auto& texture3d>
    void CreateTexture3D(const uint3& res, DXGI_FORMAT format, const void* texture_data = nullptr) {
        D3D11_TEXTURE3D_DESC desc {
            .Width = res.x,
            .Height = res.y,
            .Depth = res.z,
			.MipLevels = 1,
            .Format = format,
            .Usage = D3D11_USAGE_DEFAULT,
            .BindFlags =  D3D11_BIND_UNORDERED_ACCESS | D3D11_BIND_SHADER_RESOURCE
        };

        D3D11_SUBRESOURCE_DATA subresource;
        subresource.SysMemPitch = res.x * 8;
        subresource.SysMemSlicePitch = res.x * res.y * 8;
        subresource.pSysMem = texture_data;
        
        device->CreateTexture3D(&desc, texture_data ? &subresource : nullptr, &texture3d);
    }

	template <auto& device, auto& resource, auto& srv>
	void CreateSRV() {
		device->CreateShaderResourceView(resource, nullptr, &srv);
	}

	template <auto& device, auto& res, auto& uav, D3D11_UNORDERED_ACCESS_VIEW_DESC* desc = nullptr>
	void CreateUAV() {
		device->CreateUnorderedAccessView(res, desc, &uav);
	}

	template <auto& device, auto& sampler_state>
	void CreateSamplerState() {
		D3D11_SAMPLER_DESC desc = {};
		desc.Filter = D3D11_FILTER_MIN_MAG_LINEAR_MIP_POINT;
		desc.AddressU = D3D11_TEXTURE_ADDRESS_WRAP;
		desc.AddressV = D3D11_TEXTURE_ADDRESS_WRAP;
		desc.AddressW = D3D11_TEXTURE_ADDRESS_WRAP;
		device->CreateSamplerState(&desc, &sampler_state);
	}
	
	template <auto& device, auto& blend_state>
	void CreateBlendState() {
		D3D11_BLEND_DESC blend_desc = {};
		blend_desc.RenderTarget[0].BlendEnable = TRUE;
		blend_desc.RenderTarget[0].SrcBlend = D3D11_BLEND_SRC_ALPHA;
		blend_desc.RenderTarget[0].DestBlend = D3D11_BLEND_INV_SRC_ALPHA;
		blend_desc.RenderTarget[0].BlendOp = D3D11_BLEND_OP_ADD;
		blend_desc.RenderTarget[0].SrcBlendAlpha = D3D11_BLEND_ONE;
		blend_desc.RenderTarget[0].DestBlendAlpha = D3D11_BLEND_INV_SRC_ALPHA;
		blend_desc.RenderTarget[0].BlendOpAlpha = D3D11_BLEND_OP_ADD;
		blend_desc.RenderTarget[0].RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_ALL;
		device->CreateBlendState(&blend_desc, &blend_state);
	}
}
#line 4 "C:/Users/stain/RsyncDemo/src/main.cpp"
#line 1 "C:/Users/stain/RsyncDemo/inc/audio.h"


bool Audio_Init();
void Audio_Update();
void Audio_Destroy();
#line 5 "C:/Users/stain/RsyncDemo/src/main.cpp"
#line 1 "C:/Users/stain/RsyncDemo/inc/mesh_pass.h"

#line 3 "C:/Users/stain/RsyncDemo/inc/mesh_pass.h"
#line 4 "C:/Users/stain/RsyncDemo/inc/mesh_pass.h"
#line 1 "C:/Users/stain/RsyncDemo/inc/mesh.h"

#line 3 "C:/Users/stain/RsyncDemo/inc/mesh.h"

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
#line 5 "C:/Users/stain/RsyncDemo/inc/mesh_pass.h"
#line 1 "C:/Users/stain/RsyncDemo/inc/shaders/cube_shader.h"

static const char g_cube_src[] = R"SMOL(cbuffer ConstantBuffer:register(b0){row_major float4x4 model;row_major float4x4 view;row_major float4x4 proj;float height;float width;float spacing;float time;float grid_x;float grid_y;float thinning_distance;float far_blade_distance;float3 camera_position;uint blade_chunk;uint max_blades;uint min_blades;float wind_speed;float wind_strength;};struct Box{float3 center;float3 extents;float padding;};bool IsBoxInsidePlane(Box box,float4 plane){return dot(plane.xyz,box.center)+plane.w>=-dot(abs(plane.xyz),box.extents)-length(plane.xz)*box.padding;}bool IsBoxInFrustum(Box box,float4x4 view_projection){float4 row0=view_projection[0],row1=view_projection[1],row2=view_projection[2],row3=view_projection[3];return!IsBoxInsidePlane(box,row3+row0)?false:!IsBoxInsidePlane(box,row3-row0)?false:!IsBoxInsidePlane(box,row3+row1)?false:!IsBoxInsidePlane(box,row3-row1)?false:!IsBoxInsidePlane(box,row2)?false:IsBoxInsidePlane(box,row3-row2);}float Hash(uint seed){seed=(seed^61u^seed>>16u)*9u;seed=(seed^seed>>4u)*668265261u;seed^=seed>>15u;return float(seed)/4294967296.;}float noise(float3 x){float3 p=floor(x);x=frac(x);x=x*x*(float3(3.,3.,3.)-float3(2.,2.,2.)*x);float n=p.x+p.y*57.+113.*p.z;return lerp(lerp(lerp(Hash(n),Hash(n+1.),x.x),lerp(Hash(n+57.),Hash(n+58.),x.x),x.y),lerp(lerp(Hash(n+113.),Hash(n+114.),x.x),lerp(Hash(n+170.),Hash(n+171.),x.x),x.y),x.z);}float perlinTile(float3 p,float freq){float3 Pi=fmod(floor(p),freq);p=frac(p);p=p*p*p*(p*(p*6.-15.)+10.);float n000=noise(Pi+float3(0,0,0)),n100=noise(fmod(Pi+float3(1,0,0),freq)),n010=noise(fmod(Pi+float3(0,1,0),freq)),n110=noise(fmod(Pi+float3(1,1,0),freq)),n001=noise(fmod(Pi+float3(0,0,1),freq)),n101=noise(fmod(Pi+float3(1,0,1),freq)),n011=noise(fmod(Pi+float3(0,1,1),freq));freq=noise(fmod(Pi+float3(1,1,1),freq));return lerp(lerp(lerp(n000,n100,p.x),lerp(n010,n110,p.x),p.y),lerp(lerp(n001,n101,p.x),lerp(n011,freq,p.x),p.y),p.z);}float perlin(float3 p,float freq,int octaveCount){float sum=0.,weightSum=0.,weight=.5;for(int oct=0;oct++<octaveCount;){float val=perlinTile(p*freq,freq);sum+=val*weight;weightSum+=weight;weight*=.5;freq*=2.;}return saturate(sum/weightSum);}float2 RandomPointInCircle(uint seed,float radius){radius*=sqrt(Hash(seed));float theta=Hash(seed+1u)*2.*acos(-1.);return float2(radius*cos(theta),radius*sin(theta));}struct VertexDesc{float3 position:POS;float3 normal:NRM;};struct PixelDesc{float4 position:SV_POSITION;float4 color:COL;};PixelDesc vs_main(VertexDesc input){PixelDesc output;output.position=mul(mul(mul(float4(input.position,1),model),view),proj);output.color=float4(input.normal*.5+.5,1);return output;}float4 ps_main(PixelDesc pixel):SV_TARGET{return pixel.color;})SMOL";
#line 6 "C:/Users/stain/RsyncDemo/inc/mesh_pass.h"

static ID3D11VertexShader* vs = nullptr;
static ID3D11PixelShader* ps = nullptr;

static ID3D11Buffer* vbuf = nullptr;
static ID3D11Buffer* ibuf = nullptr;
static ID3D11InputLayout* input_layout = nullptr;

static Mesh s_sphere;

static float torus_sdf(float3 p) {
    float2 t = float2(1.5f, 0.25f);
    float length_bs = length(float2(p.x, p.z));
    float2 q = float2(length_bs - t.x, p.y);
    return length(q) - t.y;
}

template<auto& device>
void InitMesh()
{
    using namespace TCC;

    GenerateMesh(36, 0.15f, float3(-3.f, -3.f, -3.f), torus_sdf, &s_sphere);

    CreateBuffer<device, vbuf, BufferType::Vertex>(s_sphere.vertex_count * sizeof(Vertex), s_sphere.verts);
    CreateBuffer<device, ibuf, BufferType::Index>(s_sphere.index_count * sizeof(u32), s_sphere.indices);

    CreateVertexShader<device, input_layout, vs, g_cube_src>();
    CreatePixelShader<device, ps, g_cube_src>();
}

template<auto& context>
void DrawMesh()
{
    context->IASetInputLayout(input_layout);
    static constexpr UINT stride = sizeof(Vertex);
    static constexpr UINT offset = 0;
    context->IASetVertexBuffers(0, 1, &vbuf, &stride, &offset);
    context->IASetIndexBuffer(ibuf, DXGI_FORMAT_R32_UINT, 0);

    context->VSSetShader(vs, nullptr, 0);
    context->PSSetShader(ps, nullptr, 0);

    // draw yo shit here
    context->DrawIndexed(s_sphere.index_count, 0, 0);
}
#line 6 "C:/Users/stain/RsyncDemo/src/main.cpp"
#line 1 "C:/Users/stain/RsyncDemo/inc/text.h"

#line 3 "C:/Users/stain/RsyncDemo/inc/text.h"
#line 4 "C:/Users/stain/RsyncDemo/inc/text.h"
#line 1 "C:/Users/stain/RsyncDemo/inc/texture.h"

#line 1 "C:/Users/stain/RsyncDemo/inc/common.h"


#define S_INL __forceinline

using u8 = unsigned char;
using u16 = unsigned short;
using u32 = unsigned int;
using u64 = unsigned long long;
using f32 = float;
using f64 = double;

#define ALIN 0 // SMOL_TODO: allen add some cmake flag to enable this just for your macbook shit pls

#ifdef _DEBUG
#line 16 "C:/Users/stain/RsyncDemo/inc/common.h"
#include "stdio.h"
static inline void DebugPrint(const char* format, ...)
{
    char buffer[1024];

    va_list args;
    va_start(args, format);
    vsnprintf(buffer, sizeof(buffer), format, args);
    va_end(args);

    OutputDebugStringA(buffer);
}
#endif
#line 3 "C:/Users/stain/RsyncDemo/inc/texture.h"
#line 4 "C:/Users/stain/RsyncDemo/inc/texture.h"

enum class TextureType : u32 {
	None = 0,
	Noise2D,
	Text,
};

void GenerateText(const int2& res, const int2& pos, const u32 size, const char* text, u8* out_tex_data);
void GenerateWorley(const u32 res, u16* out_tex_data);
void GenerateErosion(const u32 res, u16* out_tex_data);
void GenerateWeather(const u32 res, u16* out_tex_data);
#line 5 "C:/Users/stain/RsyncDemo/inc/text.h"
#line 1 "C:/Users/stain/RsyncDemo/inc/shaders/texquad_shader.h"

static const char g_texquad_src[] = R"SMOL(struct VSInput{float2 pos:POS;float2 uv:TEX;};struct VSOutput{float4 pos:SV_Position;float2 uv:TEXCOORD;};Texture2D tex:register(t0);SamplerState smp:register(s0);VSOutput vs_main(VSInput input){VSOutput o;o.pos=float4(input.pos,0.,1.);o.uv=input.uv;return o;}float4 ps_main(VSOutput i):SV_Target{return tex.Sample(smp,i.uv);})SMOL";
#line 6 "C:/Users/stain/RsyncDemo/inc/text.h"

static ID3D11VertexShader* quad_vs = nullptr;
static ID3D11PixelShader* quad_ps = nullptr;

static ID3D11Buffer* quad_vbuf = nullptr;
static ID3D11InputLayout* q_input_layout = nullptr;

static ID3D11Texture2D* test_tex2d = nullptr;
static ID3D11ShaderResourceView* test_srv = nullptr;

static float quad_vertices[] = { // x, y, u, v
    -0.5f,  0.5f, 0.f, 0.f,
    0.5f, -0.5f, 1.f, 1.f,
    -0.5f, -0.5f, 0.f, 1.f,
    -0.5f,  0.5f, 0.f, 0.f,
    0.5f,  0.5f, 1.f, 0.f,
    0.5f, -0.5f, 1.f, 1.f
};
static u32 quad_stride = 4 * sizeof(float);
static u32 quad_num_verts = sizeof(quad_vertices) / quad_stride;

template<auto& device>
void InitText()
{
    using namespace TCC;

    static constexpr int2 TEXT_RES = {512, 256};
    static constexpr int2 TEXT_POS = {32, 32};
    static constexpr u32 TEXT_SIZE = 72;
    u8* text_mem = new u8[TEXT_RES.x * TEXT_RES.y * 4];
    GenerateText(TEXT_RES, TEXT_POS, TEXT_SIZE, "bullshit", text_mem);
    CreateTexture2D<device, test_tex2d>(TEXT_RES, DXGI_FORMAT_R8G8B8A8_UNORM, text_mem);
    CreateSRV<device, test_tex2d, test_srv>();
    delete[] text_mem;

    CreateBuffer<device, quad_vbuf, BufferType::Vertex>(sizeof(quad_vertices), quad_vertices);
    CreateVertexShader<device, q_input_layout, quad_vs, g_texquad_src, true>(); // bool is for quad
    CreatePixelShader<device, quad_ps, g_texquad_src>();
}

template<auto& context, auto& rtv, auto& dsv, auto& sampler_state>
void DrawTextQuad()
{
    static constexpr UINT offset = 0;
    context->IASetInputLayout(q_input_layout);
    context->OMSetRenderTargets(1, &rtv, dsv);
    context->VSSetShader(quad_vs, nullptr, 0);
    context->PSSetShader(quad_ps, nullptr, 0);
    context->PSSetShaderResources(0, 1, &test_srv);
    context->PSSetSamplers(0, 1, &sampler_state);
    context->IASetVertexBuffers(0, 1, &quad_vbuf, &quad_stride, &offset);
    context->Draw(quad_num_verts, 0);
}
#line 7 "C:/Users/stain/RsyncDemo/src/main.cpp"
#line 1 "C:/Users/stain/RsyncDemo/inc/grass.h"

#line 3 "C:/Users/stain/RsyncDemo/inc/grass.h"
#line 4 "C:/Users/stain/RsyncDemo/inc/grass.h"
#line 1 "C:/Users/stain/RsyncDemo/inc/shaders/grass_shader.h"

static const char g_grass_src[] = R"SMOL(cbuffer ConstantBuffer:register(b0){row_major float4x4 model;row_major float4x4 view;row_major float4x4 proj;float height;float width;float spacing;float time;float grid_x;float grid_y;float thinning_distance;float far_blade_distance;float3 camera_position;uint blade_chunk;uint max_blades;uint min_blades;float wind_speed;float wind_strength;};struct Box{float3 center;float3 extents;float padding;};bool IsBoxInsidePlane(Box box,float4 plane){return dot(plane.xyz,box.center)+plane.w>=-dot(abs(plane.xyz),box.extents)-length(plane.xz)*box.padding;}bool IsBoxInFrustum(Box box,float4x4 view_projection){float4 row0=view_projection[0],row1=view_projection[1],row2=view_projection[2],row3=view_projection[3];return!IsBoxInsidePlane(box,row3+row0)?false:!IsBoxInsidePlane(box,row3-row0)?false:!IsBoxInsidePlane(box,row3+row1)?false:!IsBoxInsidePlane(box,row3-row1)?false:!IsBoxInsidePlane(box,row2)?false:IsBoxInsidePlane(box,row3-row2);}float Hash(uint seed){seed=(seed^61u^seed>>16u)*9u;seed=(seed^seed>>4u)*668265261u;seed^=seed>>15u;return float(seed)/4294967296.;}float noise(float3 x){float3 p=floor(x);x=frac(x);x=x*x*(float3(3.,3.,3.)-float3(2.,2.,2.)*x);float n=p.x+p.y*57.+113.*p.z;return lerp(lerp(lerp(Hash(n),Hash(n+1.),x.x),lerp(Hash(n+57.),Hash(n+58.),x.x),x.y),lerp(lerp(Hash(n+113.),Hash(n+114.),x.x),lerp(Hash(n+170.),Hash(n+171.),x.x),x.y),x.z);}float perlinTile(float3 p,float freq){float3 Pi=fmod(floor(p),freq);p=frac(p);p=p*p*p*(p*(p*6.-15.)+10.);float n000=noise(Pi+float3(0,0,0)),n100=noise(fmod(Pi+float3(1,0,0),freq)),n010=noise(fmod(Pi+float3(0,1,0),freq)),n110=noise(fmod(Pi+float3(1,1,0),freq)),n001=noise(fmod(Pi+float3(0,0,1),freq)),n101=noise(fmod(Pi+float3(1,0,1),freq)),n011=noise(fmod(Pi+float3(0,1,1),freq));freq=noise(fmod(Pi+float3(1,1,1),freq));return lerp(lerp(lerp(n000,n100,p.x),lerp(n010,n110,p.x),p.y),lerp(lerp(n001,n101,p.x),lerp(n011,freq,p.x),p.y),p.z);}float perlin(float3 p,float freq,int octaveCount){float sum=0.,weightSum=0.,weight=.5;for(int oct=0;oct++<octaveCount;){float val=perlinTile(p*freq,freq);sum+=val*weight;weightSum+=weight;weight*=.5;freq*=2.;}return saturate(sum/weightSum);}float2 RandomPointInCircle(uint seed,float radius){radius*=sqrt(Hash(seed));float theta=Hash(seed+1u)*2.*acos(-1.);return float2(radius*cos(theta),radius*sin(theta));}float2 PatchCenter(uint2 tile){return(tile+.5-float2(grid_x,grid_y)*.5)*spacing;}float EaseIn(float t){return pow(t,2.);}float Remap(float value){return 2.*acos(-1.)*value;}float Noise2D(float2 p){int2 i=int2(floor(p));p=frac(p);p=p*p*(3.-2.*p);return lerp(lerp(Hash(uint(i.x+i.y*57)),Hash(uint(i.x+1+i.y*57)),p.x),lerp(Hash(uint(i.x+(i.y+1)*57)),Hash(uint(i.x+1+(i.y+1)*57)),p.x),p.y);}float3 ApplyWind(float3 position){float wind_angle=Remap(Noise2D(position.xz*.05+.05*time)),wind_noise=Noise2D(position.xz*.25+time*wind_speed);wind_noise=EaseIn(sin(EaseIn(wind_noise)))*1.25*wind_strength;return float3(cos(wind_angle),0,sin(wind_angle))*wind_noise;}void MakePersistentLength(float3 v0,inout float3 v1,inout float3 v2,float blade_length){float3 v01=v1-v0,v12=v2-v1;blade_length/=(2.*length(v2-v0)+(length(v01)+length(v12)))/3.;v1=v0+v01*blade_length;v2=v1+v12*blade_length;}struct PatchChunk{float2 tile;float first_blade;float blade_count;};
#ifdef CS
AppendStructuredBuffer<PatchChunk> visible_chunks:register(u0),visible_far_chunks:register(u1);[numthreads(32,32,1)]void cs_main(uint3 id:SV_DispatchThreadID){if(any(id.xy>=uint2(grid_x,grid_y)))return;uint2 tile=id.xy;float2 xz=PatchCenter(tile);Box box;box.center=float3(xz.x,height*.5,xz.y);float max_width=width*7.;box.extents=float3(spacing*.5,height*.5+max_width,spacing*.5);box.padding=height+max_width*1.5;if(IsBoxInFrustum(box,transpose(mul(view,proj)))){float camera_distance=length(camera_position-box.center),lod=smoothstep(0.,thinning_distance,camera_distance);PatchChunk chunk;chunk.tile=tile;chunk.blade_count=lerp(float(max_blades),float(min_blades),lod);[loop]for(uint first=0;float(first)<chunk.blade_count;first+=blade_chunk){chunk.first_blade=first;if(camera_distance<far_blade_distance)visible_chunks.Append(chunk);else visible_far_chunks.Append(chunk);}}}
#else
StructuredBuffer<PatchChunk> visible_chunks:register(t0);struct PixelDesc{float4 position:SV_Position;float uv:TEXCOORD0;};
#ifdef FAR_BLADES
#define MAX_VERTS 5u
#else
#define MAX_VERTS 11u
#endif
PixelDesc vs_main(uint i_id:SV_InstanceID,uint v_id:SV_VertexID){PatchChunk chunk=visible_chunks[i_id];uint2 tile=chunk.tile;uint blade=chunk.first_blade+v_id/MAX_VERTS,vert=v_id%MAX_VERTS;float t=(vert>>1)/float(MAX_VERTS/2),lod_fade=saturate(chunk.blade_count-blade),widen=min(max_blades/chunk.blade_count,7.);widen=width*(1.-t)*widen*lod_fade;blade=tile.x*73856093u^tile.y*19349669u^blade*83492791u;float2 xz=PatchCenter(tile)+(float2(Hash(blade),Hash(blade+1u))-.5)*spacing;float rotation=Hash(blade^2654435769u)*2.*acos(-1.);float3 p0=float3(xz.x,0,xz.y),p1=p0+float3(0,height*.5,0),blade_direction=float3(cos(rotation),0,sin(rotation)),p2=p0+float3(0,1,0)*height+blade_direction*height*(.3+.4*Hash(blade^2246822507u))+ApplyWind(p0);MakePersistentLength(p0,p1,p2,height);float3 pos=lerp(p0,lerp(lerp(p0,p1,t),lerp(p1,p2,t),t),lod_fade),side_direction=float3(-blade_direction.z,0,blade_direction.x);blade_direction=normalize(lerp(p1-p0,p2-p1,t));p1=cross(side_direction,blade_direction);p0=normalize(camera_position-pos);rotation=saturate(dot(p1.xz,p0.xz));pos+=side_direction*(vert&1?1:-1)*widen*.5+normalize(cross(p0,p1))*(1.-pow(rotation,4.))*widen;PixelDesc output;output.position=mul(mul(float4(pos,1),view),proj);output.uv=t;return output;}float4 ps_main(PixelDesc pixel):SV_TARGET{float3 base_color=float3(.05,.2,.01),tip_color=float3(.5,.5,.1);base_color=lerp(base_color,tip_color,pow(pixel.uv,4.));return float4(base_color,1);}
#endif)SMOL";
#line 5 "C:/Users/stain/RsyncDemo/inc/grass.h"

static ID3D11VertexShader* grass_vs = nullptr;
static ID3D11VertexShader* grass_far_vs = nullptr;
static ID3D11PixelShader* grass_ps = nullptr;
static ID3D11ComputeShader* grass_cs = nullptr;
static ID3D11VertexShader* ground_vs = nullptr;
static ID3D11PixelShader* ground_ps = nullptr;

static ID3D11Buffer* indirect_grass_buffer = nullptr;
static ID3D11Buffer* visible_chunks_buffer = nullptr;
static ID3D11Buffer* visible_far_chunks_buffer = nullptr;
static ID3D11Buffer* grass_index_buffer = nullptr;

static ID3D11ShaderResourceView* visible_chunks_srv = nullptr;
static ID3D11ShaderResourceView* visible_far_chunks_srv = nullptr;

static ID3D11UnorderedAccessView* visible_chunks_uav = nullptr;
static ID3D11UnorderedAccessView* visible_far_chunks_uav = nullptr;

struct DrawIndexedIndirectArgs
{
    uint index_count;
    uint instance_count;
    uint start_index;
    int base_vertex;
    uint start_instance;
};

static constexpr u8 blade_indices[] = {
    0, 1, 2,   2, 1, 3,
    2, 3, 4,   4, 3, 5,
    4, 5, 6,   6, 5, 7,
    6, 7, 8,   8, 7, 9,
    8, 9, 10, 
};

// Blades in one patch
static constexpr u32 blades = 1024;
static constexpr u32 min_blades = 64;
// Hack for draw indirect count, by dividing the patch into chunks
// where each "chunk" is a seperate instance
// so if u only need to do say 128 blades
// 2 instances are drawn as 64 blades each
// could technically do one blade per instance, 
// but low vertex counts are terrible for occupancy
static constexpr u32 blade_chunk = 64;
static constexpr u32 grid_size = 128;
static constexpr u32 grass_groups = (grid_size + 32 - 1) / 32; // 32 = cs dispatch width
static constexpr u32 blade_verts = 11;
static constexpr u32 blade_index_count = 27;
static constexpr u32 far_blade_verts = 5;
static constexpr u32 far_blade_index_count = 9;

template<auto& device>
void InitGrass()
{
    using namespace TCC;

    DrawIndexedIndirectArgs args[]
    {
        { .index_count = blade_chunk * blade_index_count },
        { .index_count = blade_chunk * far_blade_index_count, .start_index = blade_chunk * blade_index_count },
    };
    CreateBuffer<device, indirect_grass_buffer, BufferType::Indirect>(sizeof(args), args); 

    static constexpr u32 max_grass_count = grid_size * grid_size * (blades / blade_chunk);
    CreateBuffer<device, visible_chunks_buffer, BufferType::Structured>(max_grass_count * sizeof(float4), nullptr, sizeof(float4));
    D3D11_UNORDERED_ACCESS_VIEW_DESC uav_desc = {
        .Format = DXGI_FORMAT_UNKNOWN,
        .ViewDimension = D3D11_UAV_DIMENSION_BUFFER,
        .Buffer = { .NumElements = max_grass_count, .Flags = D3D11_BUFFER_UAV_FLAG_APPEND },
    };
    device->CreateUnorderedAccessView(visible_chunks_buffer, &uav_desc, &visible_chunks_uav);
    device->CreateShaderResourceView(visible_chunks_buffer, nullptr, &visible_chunks_srv);
    CreateBuffer<device, visible_far_chunks_buffer, BufferType::Structured>(max_grass_count * sizeof(float4), nullptr, sizeof(float4));
    device->CreateUnorderedAccessView(visible_far_chunks_buffer, &uav_desc, &visible_far_chunks_uav);
    device->CreateShaderResourceView(visible_far_chunks_buffer, nullptr, &visible_far_chunks_srv);

    // Stupid hack for no draw indirect count, since now "instances" are just chunks of patches
    // Could prolly do another compute pass for blades, but GPU no likey 11 vertex instancing
    static u16 grass_indices[blade_chunk * (blade_index_count + far_blade_index_count)];
    for (u32 i = 0; i < blade_chunk * blade_index_count; i++)
        grass_indices[i] = (i / blade_index_count) * blade_verts + blade_indices[i % blade_index_count];
    for (u32 i = 0; i < blade_chunk * far_blade_index_count; i++)
        grass_indices[blade_chunk * blade_index_count + i] = (i / far_blade_index_count) * far_blade_verts + blade_indices[i % far_blade_index_count];

    CreateBuffer<device, grass_index_buffer, BufferType::Index>(sizeof(grass_indices), grass_indices);

    CreateVertexShader<device, grass_vs, g_grass_src>();
    static constexpr D3D_SHADER_MACRO grass_far_macros[] = { { "FAR_BLADES", "1" }, { nullptr, nullptr } };
    CreateVertexShader<device, grass_far_vs, g_grass_src>(grass_far_macros);
    CreatePixelShader<device, grass_ps, g_grass_src>();
    static constexpr D3D_SHADER_MACRO grass_cs_macros[] = { { "CS", "1" }, { nullptr, nullptr } };
    CreateComputeShader<device, grass_cs, g_grass_src, grass_cs_macros>();
}

template<auto& constants>
void UpdateGrass()
{
    constants.height = 0.5f;
    constants.grid_x = (float)grid_size; 
    constants.grid_y = (float)grid_size;
    constants.spacing = 2.5f;
    constants.width = 0.05f;
    constants.thinning_distance = 100.f;
    constants.max_blades = blades;
    constants.min_blades = min_blades;
    constants.blade_chunk = blade_chunk;
    constants.far_blade_distance = 40.f;
    constants.wind_speed = 0.5f;
    constants.wind_strength = 0.33f;
}

template<auto& context>
void DrawGrass()
{
    static constexpr UINT zeros[2] = {};
    ID3D11UnorderedAccessView* chunk_uavs[] = {visible_chunks_uav, visible_far_chunks_uav};
    context->CSSetUnorderedAccessViews(0, 2, chunk_uavs, zeros);
    context->CSSetShader(grass_cs, nullptr, 0);
    context->Dispatch(grass_groups, grass_groups, 1);
    ID3D11UnorderedAccessView* null_uavs[2] = {};
    context->CSSetUnorderedAccessViews(0, 2, null_uavs, nullptr);

    context->CopyStructureCount(indirect_grass_buffer, 4, visible_chunks_uav);
    context->CopyStructureCount(indirect_grass_buffer, sizeof(DrawIndexedIndirectArgs) + 4, visible_far_chunks_uav);

    context->IASetInputLayout(nullptr);

    context->IASetIndexBuffer(grass_index_buffer, DXGI_FORMAT_R16_UINT, 0);
    context->VSSetShader(grass_vs, nullptr, 0);
    context->PSSetShader(grass_ps, nullptr, 0);
    context->VSSetShaderResources(0, 1, &visible_chunks_srv);
    context->DrawIndexedInstancedIndirect(indirect_grass_buffer, 0);

    // Cheaper version with far blades, saves a fuck ton of time
    context->VSSetShader(grass_far_vs, nullptr, 0);
    context->VSSetShaderResources(0, 1, &visible_far_chunks_srv);
    context->DrawIndexedInstancedIndirect(indirect_grass_buffer, sizeof(DrawIndexedIndirectArgs));

    // Add ground to remove the spacing in between
    context->VSSetShader(ground_vs, nullptr, 0);
    context->PSSetShader(ground_ps, nullptr, 0);
    context->Draw(6, 0);
}
#line 8 "C:/Users/stain/RsyncDemo/src/main.cpp"
#line 1 "C:/Users/stain/RsyncDemo/inc/shaders/ground_shader.h"

static const char g_ground_src[] = R"SMOL(cbuffer ConstantBuffer:register(b0){row_major float4x4 model;row_major float4x4 view;row_major float4x4 proj;float height;float width;float spacing;float time;float grid_x;float grid_y;float thinning_distance;float far_blade_distance;float3 camera_position;uint blade_chunk;uint max_blades;uint min_blades;float wind_speed;float wind_strength;};struct Box{float3 center;float3 extents;float padding;};bool IsBoxInsidePlane(Box box,float4 plane){return dot(plane.xyz,box.center)+plane.w>=-dot(abs(plane.xyz),box.extents)-length(plane.xz)*box.padding;}bool IsBoxInFrustum(Box box,float4x4 view_projection){float4 row0=view_projection[0],row1=view_projection[1],row2=view_projection[2],row3=view_projection[3];return!IsBoxInsidePlane(box,row3+row0)?false:!IsBoxInsidePlane(box,row3-row0)?false:!IsBoxInsidePlane(box,row3+row1)?false:!IsBoxInsidePlane(box,row3-row1)?false:!IsBoxInsidePlane(box,row2)?false:IsBoxInsidePlane(box,row3-row2);}float Hash(uint seed){seed=(seed^61u^seed>>16u)*9u;seed=(seed^seed>>4u)*668265261u;seed^=seed>>15u;return float(seed)/4294967296.;}float noise(float3 x){float3 p=floor(x);x=frac(x);x=x*x*(float3(3.,3.,3.)-float3(2.,2.,2.)*x);float n=p.x+p.y*57.+113.*p.z;return lerp(lerp(lerp(Hash(n),Hash(n+1.),x.x),lerp(Hash(n+57.),Hash(n+58.),x.x),x.y),lerp(lerp(Hash(n+113.),Hash(n+114.),x.x),lerp(Hash(n+170.),Hash(n+171.),x.x),x.y),x.z);}float perlinTile(float3 p,float freq){float3 Pi=fmod(floor(p),freq);p=frac(p);p=p*p*p*(p*(p*6.-15.)+10.);float n000=noise(Pi+float3(0,0,0)),n100=noise(fmod(Pi+float3(1,0,0),freq)),n010=noise(fmod(Pi+float3(0,1,0),freq)),n110=noise(fmod(Pi+float3(1,1,0),freq)),n001=noise(fmod(Pi+float3(0,0,1),freq)),n101=noise(fmod(Pi+float3(1,0,1),freq)),n011=noise(fmod(Pi+float3(0,1,1),freq));freq=noise(fmod(Pi+float3(1,1,1),freq));return lerp(lerp(lerp(n000,n100,p.x),lerp(n010,n110,p.x),p.y),lerp(lerp(n001,n101,p.x),lerp(n011,freq,p.x),p.y),p.z);}float perlin(float3 p,float freq,int octaveCount){float sum=0.,weightSum=0.,weight=.5;for(int oct=0;oct++<octaveCount;){float val=perlinTile(p*freq,freq);sum+=val*weight;weightSum+=weight;weight*=.5;freq*=2.;}return saturate(sum/weightSum);}float2 RandomPointInCircle(uint seed,float radius){radius*=sqrt(Hash(seed));float theta=Hash(seed+1u)*2.*acos(-1.);return float2(radius*cos(theta),radius*sin(theta));}float4 vs_main(uint v_id:SV_VertexID):SV_Position{uint corner=v_id<3?v_id:6-v_id;float2 xz=(float2(corner&1,corner>>1)-.5)*float2(grid_x,grid_y)*spacing;return mul(mul(float4(xz.x,0,xz.y,1),view),proj);}float4 ps_main():SV_TARGET{return float4(.05,.2,.01,1);})SMOL";
#line 9 "C:/Users/stain/RsyncDemo/src/main.cpp"
#line 1 "C:/Users/stain/RsyncDemo/inc/clouds.h"

#line 3 "C:/Users/stain/RsyncDemo/inc/clouds.h"
#line 4 "C:/Users/stain/RsyncDemo/inc/clouds.h"
#line 1 "C:/Users/stain/RsyncDemo/inc/shaders/noisetex_shader.h"

static const char g_noisetex_src[] = R"SMOL(RWTexture3D<float4> wrl,ers;float Hash(uint seed){seed=(seed^61u^seed>>16u)*9u;seed=(seed^seed>>4u)*668265261u;seed^=seed>>15u;return float(seed)/4294967296.;}float3 hash3(float3 c){uint3 u=uint3(c);uint s=u.x*73856093u^u.y*19349663u^u.z*83492791u;return float3(Hash(s),Hash(s+1u),Hash(s+2u));}float noise(float3 x){float3 p=floor(x);x=frac(x);x=x*x*(float3(3.,3.,3.)-float3(2.,2.,2.)*x);float n=p.x+p.y*57.+113.*p.z;return lerp(lerp(lerp(Hash(n),Hash(n+1.),x.x),lerp(Hash(n+57.),Hash(n+58.),x.x),x.y),lerp(lerp(Hash(n+113.),Hash(n+114.),x.x),lerp(Hash(n+170.),Hash(n+171.),x.x),x.y),x.z);}float perlinTile(float3 p,float freq){float3 Pi=fmod(floor(p),freq);p=frac(p);p=p*p*p*(p*(p*6.-15.)+10.);float n000=noise(Pi+float3(0,0,0)),n100=noise(fmod(Pi+float3(1,0,0),freq)),n010=noise(fmod(Pi+float3(0,1,0),freq)),n110=noise(fmod(Pi+float3(1,1,0),freq)),n001=noise(fmod(Pi+float3(0,0,1),freq)),n101=noise(fmod(Pi+float3(1,0,1),freq)),n011=noise(fmod(Pi+float3(0,1,1),freq));freq=noise(fmod(Pi+float3(1,1,1),freq));return lerp(lerp(lerp(n000,n100,p.x),lerp(n010,n110,p.x),p.y),lerp(lerp(n001,n101,p.x),lerp(n011,freq,p.x),p.y),p.z);}float perlin(float3 p){float freq=8.,sum=0.,weightSum=0.,weight=.5;for(int oct=0;oct++<4.;){float val=perlinTile(p*freq,freq);sum+=val*weight;weightSum+=weight;weight*=.5;freq*=2.;}return saturate(sum/weightSum);}float worley(float3 p,float cellCount){p*=cellCount;float3 base=floor(p);float d=1e10;for(int z=-1;z<=1;z++)for(int y=-1;y<=1;y++)for(int x=-1;x<=1;x++){float3 c=base+float3(x,y,z);c=p-c-hash3(c-cellCount*floor(c/cellCount));d=min(d,dot(c,c));}return saturate(sqrt(d));}[numthreads(8,8,8)]void cs_main(uint3 i:SV_DispatchThreadID){float3 uvw=float3(i)/128.;float p=perlin(uvw),pw0=1.-worley(uvw,8.),pw1=1.-worley(uvw,32.),pw2=1.-worley(uvw,56.),w0=1.-worley(uvw,4.),w1=1.-worley(uvw,8.),w2=1.-worley(uvw,16.),w3=1.-worley(uvw,32.);w0=1.-worley(uvw,64.);wrl[i]=float4(saturate(pw0*.625+pw1*.25+pw2*.125+p*(1.-pw0*.625-pw1*.25-pw2*.125)),saturate(w1*.625+w2*.25+w3*.125),saturate(w2*.625+w3*.25+w0*.125),saturate(w3*.75+w0*.25));if(all(i<32u)){float3 e=float3(i)/32.;float e0=1.-worley(e,4.),e1=1.-worley(e,8.),e2=1.-worley(e,16.),e3=1.-worley(e,32.);ers[i]=float4(saturate(e0*.625+e1*.25+e2*.125),saturate(e1*.625+e2*.25+e3*.125),saturate(e2*.75+e3*.25),1.);}})SMOL";
#line 5 "C:/Users/stain/RsyncDemo/inc/clouds.h"
#line 1 "C:/Users/stain/RsyncDemo/inc/shaders/cloud_shader.h"

static const char g_cloud_src[] = R"SMOL(cbuffer ConstantBuffer:register(b0){row_major float4x4 model;row_major float4x4 view;row_major float4x4 proj;float height;float width;float spacing;float time;float grid_x;float grid_y;float thinning_distance;float far_blade_distance;float3 camera_position;uint blade_chunk;uint max_blades;uint min_blades;float wind_speed;float wind_strength;};struct Box{float3 center;float3 extents;float padding;};bool IsBoxInsidePlane(Box box,float4 plane){return dot(plane.xyz,box.center)+plane.w>=-dot(abs(plane.xyz),box.extents)-length(plane.xz)*box.padding;}bool IsBoxInFrustum(Box box,float4x4 view_projection){float4 row0=view_projection[0],row1=view_projection[1],row2=view_projection[2],row3=view_projection[3];return!IsBoxInsidePlane(box,row3+row0)?false:!IsBoxInsidePlane(box,row3-row0)?false:!IsBoxInsidePlane(box,row3+row1)?false:!IsBoxInsidePlane(box,row3-row1)?false:!IsBoxInsidePlane(box,row2)?false:IsBoxInsidePlane(box,row3-row2);}float Hash(uint seed){seed=(seed^61u^seed>>16u)*9u;seed=(seed^seed>>4u)*668265261u;seed^=seed>>15u;return float(seed)/4294967296.;}float noise(float3 x){float3 p=floor(x);x=frac(x);x=x*x*(float3(3.,3.,3.)-float3(2.,2.,2.)*x);float n=p.x+p.y*57.+113.*p.z;return lerp(lerp(lerp(Hash(n),Hash(n+1.),x.x),lerp(Hash(n+57.),Hash(n+58.),x.x),x.y),lerp(lerp(Hash(n+113.),Hash(n+114.),x.x),lerp(Hash(n+170.),Hash(n+171.),x.x),x.y),x.z);}float perlinTile(float3 p,float freq){float3 Pi=fmod(floor(p),freq);p=frac(p);p=p*p*p*(p*(p*6.-15.)+10.);float n000=noise(Pi+float3(0,0,0)),n100=noise(fmod(Pi+float3(1,0,0),freq)),n010=noise(fmod(Pi+float3(0,1,0),freq)),n110=noise(fmod(Pi+float3(1,1,0),freq)),n001=noise(fmod(Pi+float3(0,0,1),freq)),n101=noise(fmod(Pi+float3(1,0,1),freq)),n011=noise(fmod(Pi+float3(0,1,1),freq));freq=noise(fmod(Pi+float3(1,1,1),freq));return lerp(lerp(lerp(n000,n100,p.x),lerp(n010,n110,p.x),p.y),lerp(lerp(n001,n101,p.x),lerp(n011,freq,p.x),p.y),p.z);}float perlin(float3 p,float freq,int octaveCount){float sum=0.,weightSum=0.,weight=.5;for(int oct=0;oct++<octaveCount;){float val=perlinTile(p*freq,freq);sum+=val*weight;weightSum+=weight;weight*=.5;freq*=2.;}return saturate(sum/weightSum);}float2 RandomPointInCircle(uint seed,float radius){radius*=sqrt(Hash(seed));float theta=Hash(seed+1u)*2.*acos(-1.);return float2(radius*cos(theta),radius*sin(theta));}cbuffer CloudCBuf:register(b1){row_major float4x4 InvProj;row_major float4x4 InvView;float3 CamPos;float3 LightPos;float3 box_min;float3 box_max;};Texture2D<float> DepthTex;Texture3D<float4> wrl,ers;Texture2D<float4> wth;RWTexture2D<float4> SceneTex;SamplerState smp;static const float3 sigmaS=float3(.5,.5,.5),sigmaA=float3(.05,.05,.05),sigmaE=max(sigmaS+sigmaA,float3(1e-6,1e-6,1e-6));static const float EROSION_SCALE=1./128.,WEATHER_SCALE=1./256.;static const float3 SUN_COLOR=float3(1.,.95,.85),AMBIENT_COLOR=float3(.45,.55,.7);float2 rayBoxDist(float3 ro,float3 inv_ro){float3 t0=(box_min-ro)*inv_ro;inv_ro=(box_max-ro)*inv_ro;ro=min(t0,inv_ro);t0=max(t0,inv_ro);float dst_to_box=max(0,max(max(ro.x,ro.y),ro.z));return float2(dst_to_box,max(0,min(t0.x,min(t0.y,t0.z))-dst_to_box));}float hg(float g,float mu){float gg=g*g;return 1./12.566*((1.-gg)/pow(1.+gg-2.*g*mu,1.5));}float remap(float v,float lo,float hi,float newLo,float newHi){return newLo+(v-lo)/(hi-lo)*(newHi-newLo);}float heightFrac(float y){return saturate((y-box_min.y)/(box_max.y-box_min.y));}float sampleDensity(float3 p){float wind_time=time*wind_speed;float3 weather_offset=float3(wind_time,0,wind_time*.3)*.05,shape_offset=float3(wind_time,wind_time*.1,wind_time*.3)*.05,erosion_offset=float3(wind_time*.4,-wind_time,wind_time*.1)*wind_strength*.05;float4 weather=wth.SampleLevel(smp,p.xz*WEATHER_SCALE+weather_offset.xz,0);wind_time=weather.x;if(wind_time<.2)return 0.;float h=heightFrac(p.y),stratus=saturate(remap(h,0.,.1,0.,1.))*saturate(remap(h,.2,.3,1.,0.)),cumulus=saturate(remap(h,0.,.15,0.,1.))*saturate(remap(h,.7,1.,1.,0.));stratus=lerp(stratus,cumulus,weather.y);if(stratus<=0.)return 0.;weather=wrl.SampleLevel(smp,p*.005+shape_offset,0);cumulus=dot(weather.yzw,float3(.625,.25,.125));float minval=lerp(.65,-.1,wind_time);cumulus=saturate(remap(weather.x,max(cumulus-1.,minval),1.,0.,1.));cumulus=saturate(remap(cumulus,1.-wind_time,1.,0.,1.));cumulus*=stratus;if(cumulus<=0.)return 0.;minval=dot(ers.SampleLevel(smp,p*EROSION_SCALE+erosion_offset,0).xyz,float3(.625,.25,.125));minval=lerp(minval,1.-minval,saturate(h*5.));h=1.-cumulus;minval=cumulus-(1.-minval)*h*h*h*.35;return max(0.,minval)*.2;}float3 multipleOctaves(float opticalDepth,float mu){float3 luminance=0.;float a=1.,b=1.,c=1.;for(int i=0;i<4;i++){float phase=lerp(hg(-.1*c,mu),hg(.3*c,mu),.7);luminance+=b*phase*exp(-opticalDepth*sigmaE*a*.3);a*=.2;b*=.5;c*=.5;}return luminance;}float3 lightmarch(float3 p,float mu,float jitter){float3 dirToLight=normalize(LightPos);float stepSize=rayBoxDist(p,1/dirToLight).y/8,totalDensity=0.;p+=dirToLight*stepSize*(jitter-1.);for(int i=0;i<8;i++)p+=dirToLight*stepSize,totalDensity+=sampleDensity(p)*stepSize;dirToLight=multipleOctaves(totalDensity,mu);p=2.*(1.-exp(-totalDensity*2.*sigmaE));return lerp(dirToLight*p,dirToLight,.5+.5*mu);}[numthreads(8,8,1)]void cs_main(uint3 id:SV_DispatchThreadID){if(id.x>=1920||id.y>=1080)return;float2 uv=(float2(id.xy)+.5)/float2(1920.,1080.),ndc=uv*2.-1.;ndc.y=-ndc.y;float4 viewPos=mul(float4(ndc,1.,1.),InvProj);viewPos.xyz/=viewPos.w;float3 viewRay=normalize(viewPos.xyz),ro=CamPos;viewRay=normalize(mul(float4(viewRay,0.),InvView).xyz);ndc=rayBoxDist(ro,1/viewRay);float dstLimit=max(0.,min(min(1e2/(1e3-DepthTex.SampleLevel(smp,uv,0)*999.9)-ndc.x,ndc.y),9e2-ndc.x));if(dstLimit<=0.)return;viewPos=SceneTex[id.xy];dstLimit/=64;float jitter=frac(52.9829189*frac(.06711056*float(id.x)+.00583715*float(id.y)));float3 lightDir=normalize(LightPos);float mu=dot(viewRay,lightDir),phase_func=.4+lerp(hg(-.3,mu),hg(.6,mu),.5);lightDir=0.;float3 transmittance=1.;float t=ndc.x+dstLimit*jitter;for(int i=0;i<64;i++){float3 p=ro+viewRay*t;float fade=1.-saturate((t-550.)/350.);fade*=sampleDensity(p);if(fade>0.){float3 luminancesample=SUN_COLOR*6.*phase_func*lightmarch(p,mu,jitter)+AMBIENT_COLOR*lerp(.4,1.,heightFrac(p.y)),sampleT=exp(-fade*dstLimit*sigmaE);lightDir+=transmittance*luminancesample*(1.-sampleT);transmittance*=sampleT;if(all(transmittance<.01)){transmittance=0.;break;}}t+=dstLimit;}transmittance=lightDir+viewPos.xyz*transmittance;SceneTex[id.xy]=float4(transmittance,viewPos.w);})SMOL";
#line 6 "C:/Users/stain/RsyncDemo/inc/clouds.h"
#line 1 "C:/Users/stain/RsyncDemo/inc/shaders/weather_shader.h"

static const char g_weather_src[] = R"SMOL(cbuffer ConstantBuffer:register(b0){row_major float4x4 model;row_major float4x4 view;row_major float4x4 proj;float height;float width;float spacing;float time;float grid_x;float grid_y;float thinning_distance;float far_blade_distance;float3 camera_position;uint blade_chunk;uint max_blades;uint min_blades;float wind_speed;float wind_strength;};struct Box{float3 center;float3 extents;float padding;};RWTexture2D<float4> weather_tex;bool IsBoxInsidePlane(Box box,float4 plane){return dot(plane.xyz,box.center)+plane.w>=-dot(abs(plane.xyz),box.extents)-length(plane.xz)*box.padding;}bool IsBoxInFrustum(Box box,float4x4 view_projection){float4 row0=view_projection[0],row1=view_projection[1],row2=view_projection[2],row3=view_projection[3];return!IsBoxInsidePlane(box,row3+row0)?false:!IsBoxInsidePlane(box,row3-row0)?false:!IsBoxInsidePlane(box,row3+row1)?false:!IsBoxInsidePlane(box,row3-row1)?false:!IsBoxInsidePlane(box,row2)?false:IsBoxInsidePlane(box,row3-row2);}float Hash(uint seed){seed=(seed^61u^seed>>16u)*9u;seed=(seed^seed>>4u)*668265261u;seed^=seed>>15u;return float(seed)/4294967296.;}float noise(float3 x){float3 p=floor(x);x=frac(x);x=x*x*(float3(3.,3.,3.)-float3(2.,2.,2.)*x);float n=p.x+p.y*57.+113.*p.z;return lerp(lerp(lerp(Hash(n),Hash(n+1.),x.x),lerp(Hash(n+57.),Hash(n+58.),x.x),x.y),lerp(lerp(Hash(n+113.),Hash(n+114.),x.x),lerp(Hash(n+170.),Hash(n+171.),x.x),x.y),x.z);}float perlinTile(float3 p,float freq){float3 Pi=fmod(floor(p),freq);p=frac(p);p=p*p*p*(p*(p*6.-15.)+10.);float n000=noise(Pi+float3(0,0,0)),n100=noise(fmod(Pi+float3(1,0,0),freq)),n010=noise(fmod(Pi+float3(0,1,0),freq)),n110=noise(fmod(Pi+float3(1,1,0),freq)),n001=noise(fmod(Pi+float3(0,0,1),freq)),n101=noise(fmod(Pi+float3(1,0,1),freq)),n011=noise(fmod(Pi+float3(0,1,1),freq));freq=noise(fmod(Pi+float3(1,1,1),freq));return lerp(lerp(lerp(n000,n100,p.x),lerp(n010,n110,p.x),p.y),lerp(lerp(n001,n101,p.x),lerp(n011,freq,p.x),p.y),p.z);}float perlin(float3 p,float freq,int octaveCount){float sum=0.,weightSum=0.,weight=.5;for(int oct=0;oct++<octaveCount;){float val=perlinTile(p*freq,freq);sum+=val*weight;weightSum+=weight;weight*=.5;freq*=2.;}return saturate(sum/weightSum);}float2 RandomPointInCircle(uint seed,float radius){radius*=sqrt(Hash(seed));float theta=Hash(seed+1u)*2.*acos(-1.);return float2(radius*cos(theta),radius*sin(theta));}[numthreads(8,8,1)]void cs_main(uint2 id:SV_DispatchThreadID){float2 uvw=float2(id.xy)/512.;float coverage=perlin(float3(uvw,1),4.,6.);coverage=saturate((coverage-.45)*4.);float cloudType=saturate(perlin(float3(uvw+float2(.3,.7),1),2.,4.)*2.-.3);weather_tex[id.xy]=float4(coverage,cloudType,0.,1.);})SMOL";
#line 7 "C:/Users/stain/RsyncDemo/inc/clouds.h"

static ID3D11ComputeShader* cloud_noise_cs = nullptr;
static ID3D11ComputeShader* cloud_cs = nullptr;
static ID3D11ComputeShader* weather_cs = nullptr;

static ID3D11Buffer* cloud_cbuf = nullptr;

static ID3D11Texture3D* worley_tex3d = nullptr;
static ID3D11Texture3D* erosion_tex3d = nullptr;
static ID3D11Texture2D* weather_tex2d = nullptr;

static ID3D11ShaderResourceView* worley_srv = nullptr;
static ID3D11ShaderResourceView* erosion_srv = nullptr;
static ID3D11ShaderResourceView* weather_srv = nullptr;

static ID3D11UnorderedAccessView* worley_uav = nullptr;
static ID3D11UnorderedAccessView* weather_uav = nullptr;
static ID3D11UnorderedAccessView* erosion_uav = nullptr;
static ID3D11UnorderedAccessView* null_uavs[2] = {};

struct CloudConstantBuffer {
    float4x4 InverseProj;
    float4x4 InvView;
    float3 CamPos;   float _p0;
    float3 LightPos; float _p1;
    float3 BoxMin;   float _p2;
    float3 BoxMax;   float _p3;
};
static CloudConstantBuffer cloud_cbuf_data;
static_assert(sizeof(CloudConstantBuffer) % (sizeof(float4))  == 0, "To prevent alignment headaches later");

template<auto& device, auto& context>
void InitClouds()
{
    using namespace TCC;

    static constexpr u32 WORLEY_RES = 128;
    static constexpr u32 EROSION_RES = 32;
    static constexpr u32 WEATHER_RES = 512;
    CreateTexture3D<device, worley_tex3d>(uint3(WORLEY_RES), DXGI_FORMAT_R16G16B16A16_FLOAT);
    CreateTexture3D<device, erosion_tex3d>(uint3(EROSION_RES), DXGI_FORMAT_R16G16B16A16_FLOAT);
    CreateTexture2D<device, weather_tex2d>(int2(WEATHER_RES), DXGI_FORMAT_R16G16B16A16_FLOAT);
    CreateSRV<device, worley_tex3d, worley_srv>();
    CreateSRV<device, erosion_tex3d, erosion_srv>();
    CreateSRV<device, weather_tex2d, weather_srv>();
    CreateUAV<device, worley_tex3d, worley_uav>();
    CreateUAV<device, erosion_tex3d, erosion_uav>();
    CreateUAV<device, weather_tex2d, weather_uav>();

    CreateBuffer<device, cloud_cbuf, BufferType::Constant>(sizeof(CloudConstantBuffer));

    CreateComputeShader<device, cloud_noise_cs, g_noisetex_src>();
    CreateComputeShader<device, weather_cs, g_weather_src>();

    ID3D11UnorderedAccessView* uavs[] = {worley_uav, erosion_uav};
    context->CSSetUnorderedAccessViews(0, 2, uavs, nullptr);
    context->CSSetShader(cloud_noise_cs, nullptr, 0);
    context->Dispatch(16, 16, 16);
    context->CSSetUnorderedAccessViews(0, 2, null_uavs, nullptr);
    context->CSSetShader(weather_cs, nullptr, 0);
    context->CSSetUnorderedAccessViews(0, 1, &weather_uav, nullptr);
    context->Dispatch(512 / 8,  512 / 8, 1);
    context->CSSetUnorderedAccessViews(0, 1, null_uavs, nullptr);

    CreateComputeShader<device, cloud_cs, g_cloud_src>();

    cloud_cbuf_data.BoxMin = float3(-2e3f, 30.f, -2e3f);
    cloud_cbuf_data.BoxMax = float3( 2e3f, 75.f, 2e3f);
    cloud_cbuf_data.LightPos = float3(0.6f, .45f, 0.3f);
}

template<auto& context>
void UpdateClouds(const Camera& camera)
{
    cloud_cbuf_data.InverseProj = camera.GetProjectionMatrix().Inverted();
    cloud_cbuf_data.InvView = camera.GetViewMatrix().Inverted();
    cloud_cbuf_data.CamPos = camera.Position;
    TCC::UpdateConstantBuffer<context, cloud_cbuf>(cloud_cbuf_data);
}

template<auto& context, auto& output_uav, auto& depth_srv, auto& sampler_state, auto& constant_buffer>
void DrawClouds()
{
    context->OMSetRenderTargets(0, nullptr, nullptr);
    ID3D11Buffer* cloud_cbufs[] = {constant_buffer, cloud_cbuf};
    context->CSSetConstantBuffers(0, 2, cloud_cbufs);
    context->CSSetUnorderedAccessViews(0, 1, &output_uav, nullptr);
    ID3D11ShaderResourceView* srv_arr[] = {depth_srv, worley_srv, erosion_srv, weather_srv};
    context->CSSetShaderResources(0, 4, srv_arr);
    context->CSSetSamplers(0, 1, &sampler_state);
    context->CSSetShader(cloud_cs, nullptr, 0);
    context->Dispatch(1920 / 8 + 1, 1080 / 8 + 1, 1);
    ID3D11ShaderResourceView* view = nullptr;
    context->CSSetShaderResources(0, 1, &view);
    context->CSSetUnorderedAccessViews(0, 1, null_uavs, nullptr);
}
#line 10 "C:/Users/stain/RsyncDemo/src/main.cpp"

static ID3D11Device* device = nullptr;
static ID3D11DeviceContext* context = nullptr;
static IDXGISwapChain* swapchain = nullptr;

static ID3D11Texture2D* backbuffer = nullptr;
static ID3D11Texture2D* depth_buffer = nullptr;
static ID3D11RenderTargetView* rtv = nullptr;
static ID3D11DepthStencilView* dsv = nullptr;
static ID3D11UnorderedAccessView* uav = nullptr;  

static ID3D11Buffer* constant_buffer = nullptr;

static ID3D11RasterizerState* rasterizer_state = nullptr;
static ID3D11DepthStencilState* depth_stencil_state = nullptr;

static ID3D11ShaderResourceView* backbuffer_srv = nullptr;
static ID3D11ShaderResourceView* depth_srv = nullptr;

static ID3D11SamplerState* sampler_state = nullptr;
static ID3D11BlendState* blend_state = nullptr;

static Camera s_camera;

struct ConstantBuffer
{
    float4x4 model;
    float4x4 view;
    float4x4 proj;

    float height;
    float width;
    float spacing;
    float time;

    float grid_x;
    float grid_y;
    float thinning_distance;
    float far_blade_distance;

    float3 camera_position;
    u32 blade_chunk;

    u32 max_blades;
    u32 min_blades;
    float wind_speed;
    float wind_strength;
};
static ConstantBuffer constant_buffer_data;
static_assert(sizeof(ConstantBuffer) % (sizeof(float4))  == 0, "To prevent alignment headaches later");

int __stdcall WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nShowCmd)
{
#ifndef _DEBUG
    ShowCursor(0);
#endif
    Audio_Init();

    using namespace TCC;
    InitDevice<device, context, swapchain>();
    swapchain->GetBuffer(0, IID_PPV_ARGS(&backbuffer));
    device->CreateUnorderedAccessView(backbuffer, nullptr, &uav);
    device->CreateRenderTargetView(backbuffer, nullptr, &rtv);
    CreateSRV<device, backbuffer, backbuffer_srv>();

    CreateSamplerState<device, sampler_state>();

    CreateDepthBuffer<device, depth_buffer, dsv, depth_srv, 1920, 1080>();

    CreateBuffer<device, constant_buffer, BufferType::Constant>(sizeof(ConstantBuffer));
    InitMesh<device>();
    InitGrass<device>();
    InitClouds<device, context>();
    InitText<device>();

    
    CreateVertexShader<device, ground_vs, g_ground_src>();
    CreatePixelShader<device, ground_ps, g_ground_src>();

    CreateRasterizerState<device, rasterizer_state>();
    CreateDepthStencilState<device, depth_stencil_state>();
    CreateBlendState<device, blend_state>();
    
    s_camera.Rotate(g_PI, -0.08f);

    constant_buffer_data.model.SetIdentity();

    // I love 32bit
    LARGE_INTEGER frequency, previous_time;
    QueryPerformanceFrequency(&frequency);
    QueryPerformanceCounter(&previous_time);

    while(!GetAsyncKeyState(VK_ESCAPE))
    {
        PeekMessageA(0, 0, 0, 0, PM_REMOVE);  

        LARGE_INTEGER current_time;
        QueryPerformanceCounter(&current_time);
        constant_buffer_data.time += (float)(int)(current_time.LowPart - previous_time.LowPart) / (float)(int)frequency.LowPart;
        previous_time = current_time;

        Audio_Update();

        constant_buffer_data.model = float4x4::Translation(float3(0,1,0));
        constant_buffer_data.view = s_camera.GetViewMatrix();
        constant_buffer_data.proj = s_camera.GetProjectionMatrix();
        constant_buffer_data.camera_position = s_camera.Position;
        
        UpdateGrass<constant_buffer_data>();

        UpdateConstantBuffer<context, constant_buffer>(constant_buffer_data);

        UpdateClouds<context>(s_camera);

        static constexpr float clear_color[4] = {0.392f, 0.584f, 0.929f, 1.f};
        context->ClearRenderTargetView(rtv, clear_color);
        context->ClearDepthStencilView(dsv, D3D11_CLEAR_DEPTH, 1.0, 1);

        context->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
        static constexpr D3D11_VIEWPORT viewport = { 0, 0, 1920, 1080, 0, 1 };
        context->RSSetViewports(1, &viewport);
        context->RSSetState(rasterizer_state);

        context->OMSetRenderTargets(1, &rtv, dsv);
        context->OMSetDepthStencilState(depth_stencil_state, 0);
        context->OMSetBlendState(blend_state, nullptr, 0xffffffff);

        context->VSSetConstantBuffers(0, 1, &constant_buffer);
        context->CSSetConstantBuffers(0, 1, &constant_buffer);

        // meshgen render pass
        DrawMesh<context>();

        // grass pass (but im not a rapper)
        DrawGrass<context>();

        // clouds
        DrawClouds<context, uav, depth_srv, sampler_state, constant_buffer>();

        // text render pass
        DrawTextQuad<context, rtv, dsv, sampler_state>();

        swapchain->Present(1, 0);
    }
    Audio_Destroy();
}

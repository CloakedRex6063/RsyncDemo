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

	template <auto& device, auto& sampler_state, D3D11_TEXTURE_ADDRESS_MODE address = D3D11_TEXTURE_ADDRESS_WRAP>
	void CreateSamplerState() {
		D3D11_SAMPLER_DESC desc = {};
		desc.Filter = D3D11_FILTER_MIN_MAG_LINEAR_MIP_POINT;
		desc.AddressU = address;
		desc.AddressV = address;
		desc.AddressW = address;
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

static const char g_cube_src[] = R"SMOL(cbuffer ConstantBuffer:register(b0){row_major float4x4 f;row_major float4x4 C;row_major float4x4 M;float L;float N;float S;float B;float A;float v;float p;float E;float3 G;uint I;uint O;uint P;float R;float Q;};struct K{float3 t;float3 o;float a;};struct J{float3 f:POS;float3 l:NRM;};struct H{float4 f:SV_POSITION;float4 r:COL;};H vs_main(J m){H L;L.f=mul(mul(mul(float4(m.f,1),f),C),M);L.r=float4(m.l*.5+.5,1);return L;}float4 ps_main(H L):SV_TARGET{return L.r;})SMOL";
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

static const char g_texquad_src[] = R"SMOL(struct C{float2 t:POS;float2 r:TEX;};struct D{float4 t:SV_Position;float2 r:TEXCOORD;};Texture2D p:register(t0);SamplerState s:register(s0);D vs_main(C p){D S;S.t=float4(p.t,0.,1.);S.r=p.r;return S;}float4 ps_main(D S):SV_Target{return p.Sample(s,S.r);})SMOL";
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

static const char g_grass_src[] = R"SMOL(cbuffer ConstantBuffer:register(b0){row_major float4x4 f;row_major float4x4 u;row_major float4x4 l;float y;float n;float a;float z;float c;float p;float C;float x;float3 M;uint s;uint D;uint d;float S;float F;};struct A{float3 t;float3 o;float l;};bool t(A f,float4 u){return dot(u.xyz,f.t)+u.w>=-dot(abs(u.xyz),f.o)-length(u.xz)*f.l;}bool e(A f,float4x4 u){float4 l=u[0],y=u[1],p=u[2],x=u[3];return!t(f,x+l)?false:!t(f,x-l)?false:!t(f,x+y)?false:!t(f,x-y)?false:!t(f,p)?false:t(f,x-p);}float r(uint f){f=(f^61u^f>>16u)*9u;f=(f^f>>4u)*668265261u;f^=f>>15u;return float(f)/4294967296.;}float2 h(uint2 f){return(f+.5-float2(c,p)*.5)*a;}float m(float f){return pow(f,2.);}float w(float f){return 2.*acos(-1.)*f;}float b(float2 f){int2 u=int2(floor(f));f=frac(f);f=f*f*(3.-2.*f);return lerp(lerp(r(uint(u.x+u.y*57)),r(uint(u.x+1+u.y*57)),f.x),lerp(r(uint(u.x+(u.y+1)*57)),r(uint(u.x+1+(u.y+1)*57)),f.x),f.y);}float3 v(float3 f){float u=w(b(f.xz*.05+.05*z)),l=b(f.xz*.25+z*S);l=m(sin(m(l)))*1.25*F;return float3(cos(u),0,sin(u))*l;}void i(float3 f,inout float3 u,inout float3 l,float y){float3 z=u-f,x=l-u;y/=(2.*length(l-f)+(length(z)+length(x)))/3.;u=f+z*y;l=u+x*y;}struct B{float2 a;float f;float e;};
#ifdef CS
AppendStructuredBuffer<B> E:register(u0),G:register(u1);[numthreads(32,32,1)]void cs_main(uint3 f:SV_DispatchThreadID){if(any(f.xy>=uint2(c,p)))return;uint2 z=f.xy;float2 r=h(z);A F;F.t=float3(r.x,y*.5,r.y);float v=n*7.;F.o=float3(a*.5,y*.5+v,a*.5);F.l=y+v*1.5;if(e(F,transpose(mul(u,l)))){float f=length(M-F.t),l=smoothstep(0.,C,f);B u;u.a=z;u.e=lerp(float(D),float(d),l);[loop]for(uint y=0;float(y)<u.e;y+=s){u.f=y;if(f<x)E.Append(u);else G.Append(u);}}}
#else
StructuredBuffer<B> E:register(t0);struct H{float4 r:SV_Position;float u:TEXCOORD0;};
#ifdef FAR_BLADES
#define MAX_VERTS 5u
#else
#define MAX_VERTS 11u
#endif
H vs_main(uint f:SV_InstanceID,uint e:SV_VertexID){B F=E[f];uint2 z=F.a;uint x=F.f+e/MAX_VERTS,p=e%MAX_VERTS;float s=(p>>1)/float(MAX_VERTS/2),S=saturate(F.e-x),C=min(D/F.e,7.);C=n*(1.-s)*C*S;x=z.x*73856093u^z.y*19349669u^x*83492791u;float2 c=h(z)+(float2(r(x),r(x+1u))-.5)*a;float d=r(x^2654435769u)*2.*acos(-1.);float3 m=float3(c.x,0,c.y),b=m+float3(0,y*.5,0),G=float3(cos(d),0,sin(d)),t=m+float3(0,1,0)*y+G*y*(.3+.4*r(x^2246822507u))+v(m);i(m,b,t,y);float3 w=lerp(m,lerp(lerp(m,b,s),lerp(b,t,s),s),S),A=float3(-G.z,0,G.x);G=normalize(lerp(b-m,t-b,s));b=cross(A,G);m=normalize(M-w);d=saturate(dot(b.xz,m.xz));w+=A*(p&1?1:-1)*C*.5+normalize(cross(m,b))*(1.-pow(d,4.))*C;H I;I.r=mul(mul(float4(w,1),u),l);I.u=s;return I;}float4 ps_main(H f):SV_TARGET{float3 u=float3(.05,.2,.01),l=float3(.5,.5,.1);u=lerp(u,l,pow(f.u,4.));return float4(u,1);}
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

static const char g_ground_src[] = R"SMOL(cbuffer ConstantBuffer:register(b0){row_major float4x4 f;row_major float4x4 D;row_major float4x4 C;float m;float A;float B;float v;float b;float p;float E;float G;float3 I;uint P;uint R;uint Q;float O;float N;};struct M{float3 t;float3 o;float a;};float4 vs_main(uint f:SV_VertexID):SV_Position{uint m=f<3?f:6-f;float2 v=(float2(m&1,m>>1)-.5)*float2(b,p)*B;return mul(mul(float4(v.x,0,v.y,1),D),C);}float4 ps_main():SV_TARGET{return float4(.05,.2,.01,1);})SMOL";
#line 9 "C:/Users/stain/RsyncDemo/src/main.cpp"
#line 1 "C:/Users/stain/RsyncDemo/inc/clouds.h"

#line 3 "C:/Users/stain/RsyncDemo/inc/clouds.h"
#line 4 "C:/Users/stain/RsyncDemo/inc/clouds.h"
#line 1 "C:/Users/stain/RsyncDemo/inc/shaders/noisetex_shader.h"

static const char g_noisetex_src[] = R"SMOL(RWTexture3D<float4> f,l;float p(uint f){f=(f^61u^f>>16u)*9u;f=(f^f>>4u)*668265261u;f^=f>>15u;return float(f)/4294967296.;}float3 e(float3 f){uint3 d=uint3(f);uint x=d.x*73856093u^d.y*19349663u^d.z*83492791u;return float3(p(x),p(x+1u),p(x+2u));}float d(float3 f){float3 d=floor(f);f=frac(f);f=f*f*(float3(3.,3.,3.)-float3(2.,2.,2.)*f);float x=d.x+d.y*57.+113.*d.z;return lerp(lerp(lerp(p(x),p(x+1.),f.x),lerp(p(x+57.),p(x+58.),f.x),f.y),lerp(lerp(p(x+113.),p(x+114.),f.x),lerp(p(x+170.),p(x+171.),f.x),f.y),f.z);}float r(float3 f,float x){float3 l=fmod(floor(f),x);f=frac(f);f=f*f*f*(f*(f*6.-15.)+10.);float p=d(l+float3(0,0,0)),s=d(fmod(l+float3(1,0,0),x)),i=d(fmod(l+float3(0,1,0),x)),D=d(fmod(l+float3(1,1,0),x)),u=d(fmod(l+float3(0,0,1),x)),I=d(fmod(l+float3(1,0,1),x)),a=d(fmod(l+float3(0,1,1),x));x=d(fmod(l+float3(1,1,1),x));return lerp(lerp(lerp(p,s,f.x),lerp(i,D,f.x),f.y),lerp(lerp(u,I,f.x),lerp(a,x,f.x),f.y),f.z);}float c(float3 f){float x=8.,l=0.,s=0.,d=.5;for(int p=0;p++<4.;){float c=r(f*x,x);l+=c*d;s+=d;d*=.5;x*=2.;}return saturate(l/s);}float s(float3 f,float x){f*=x;float3 d=floor(f);float l=1e10;for(int s=-1;s<=1;s++)for(int p=-1;p<=1;p++)for(int i=-1;i<=1;i++){float3 u=d+float3(i,p,s);u=f-u-e(u-x*floor(u/x));l=min(l,dot(u,u));}return saturate(sqrt(l));}[numthreads(8,8,8)]void cs_main(uint3 x:SV_DispatchThreadID){float3 u=float3(x)/128.;float d=c(u),p=1.-s(u,8.),D=1.-s(u,32.),I=1.-s(u,56.),i=1.-s(u,4.),a=1.-s(u,8.),y=1.-s(u,16.),z=1.-s(u,32.);i=1.-s(u,64.);f[x]=float4(saturate(p*.625+D*.25+I*.125+d*(1.-p*.625-D*.25-I*.125)),saturate(a*.625+y*.25+z*.125),saturate(y*.625+z*.25+i*.125),saturate(z*.75+i*.25));if(all(x<32u)){float3 f=float3(x)/32.;float u=1.-s(f,4.),p=1.-s(f,8.),i=1.-s(f,16.),d=1.-s(f,32.);l[x]=float4(saturate(u*.625+p*.25+i*.125),saturate(p*.625+i*.25+d*.125),saturate(i*.75+d*.25),1.);}})SMOL";
#line 5 "C:/Users/stain/RsyncDemo/inc/clouds.h"
#line 1 "C:/Users/stain/RsyncDemo/inc/shaders/cloud_shader.h"

static const char g_cloud_src[] = R"SMOL(cbuffer ConstantBuffer:register(b0){row_major float4x4 f;row_major float4x4 c;row_major float4x4 C;float n;float l;float m;float s;float w;float x;float y;float k;float3 B;uint D;uint I;uint L;float e;float z;};struct O{float3 t;float3 a;float o;};cbuffer CloudCBuf:register(b1){row_major float4x4 N;row_major float4x4 M;float3 d;float3 i;float3 b;float3 a;};Texture2D<float> F;Texture3D<float4> E,u;Texture2D<float4> A;RWTexture2D<float4> r;SamplerState G;static const float3 H=float3(.5,.5,.5),J=float3(.05,.05,.05),K=max(H+J,float3(1e-6,1e-6,1e-6));static const float P=1./128.,Q=1./256.;static const float3 R=float3(1.,.95,.85),S=float3(.45,.55,.7);float2 p(float3 f,float3 y){float3 i=(b-f)*y;y=(a-f)*y;f=min(i,y);i=max(i,y);float G=max(0,max(max(f.x,f.y),f.z));return float2(G,max(0,min(i.x,min(i.y,i.z))-G));}float t(float f,float y){float i=f*f;return 1./12.566*((1.-i)/pow(1.+i-2.*f*y,1.5));}float T(float f,float y,float i,float x,float G){return x+(f-y)/(i-y)*(G-x);}float U(float f){return saturate((f-b.y)/(a.y-b.y));}float V(float3 f){float i=s*e;float3 y=float3(i,0,i*.3)*.05,m=float3(i,i*.1,i*.3)*.05,x=float3(i*.4,-i,i*.1)*z*.05;float4 r=A.SampleLevel(G,f.xz*Q+y.xz,0);i=r.x;if(i<.2)return 0.;float c=U(f.y),n=saturate(T(c,0.,.1,0.,1.))*saturate(T(c,.2,.3,1.,0.)),b=saturate(T(c,0.,.15,0.,1.))*saturate(T(c,.7,1.,1.,0.));n=lerp(n,b,r.y);if(n<=0.)return 0.;r=E.SampleLevel(G,f*.005+m,0);b=dot(r.yzw,float3(.625,.25,.125));float t=lerp(.65,-.1,i);b=saturate(T(r.x,max(b-1.,t),1.,0.,1.));b=saturate(T(b,1.-i,1.,0.,1.));b*=n;if(b<=0.)return 0.;t=dot(u.SampleLevel(G,f*P+x,0).xyz,float3(.625,.25,.125));t=lerp(t,1.-t,saturate(c*5.));c=1.-b;t=b-(1.-t)*c*c*c*.35;return max(0.,t)*.2;}float3 W(float f,float y){float3 i=0.;float c=1.,m=1.,b=1.;for(int r=0;r<4;r++){float s=lerp(t(-.1*b,y),t(.3*b,y),.7);i+=m*s*exp(-f*K*c*.3);c*=.2;m*=.5;b*=.5;}return i;}float3 X(float3 f,float y,float c){float3 b=normalize(i);float x=p(f,1/b).y/8,m=0.;f+=b*x*(c-1.);for(int r=0;r<8;r++)f+=b*x,m+=V(f)*x;b=W(m,y);f=2.*(1.-exp(-m*2.*K));return lerp(b*f,b,.5+.5*y);}[numthreads(8,8,1)]void cs_main(uint3 f:SV_DispatchThreadID){if(f.x>=1920||f.y>=1080)return;float2 m=(float2(f.xy)+.5)/float2(1920.,1080.),b=m*2.-1.;b.y=-b.y;float4 c=mul(float4(b,1.,1.),N);c.xyz/=c.w;float3 y=normalize(c.xyz),x=d;y=normalize(mul(float4(y,0.),M).xyz);b=p(x,1/y);float s=max(0.,min(min(1e2/(1e3-F.SampleLevel(G,m,0)*999.9)-b.x,b.y),9e2-b.x));if(s<=0.)return;c=r[f.xy];s/=64;float n=frac(52.9829189*frac(.06711056*float(f.x)+.00583715*float(f.y)));float3 l=normalize(i);float z=dot(y,l),Q=.4+lerp(t(-.3,z),t(.6,z),.5);l=0.;float3 T=1.;float e=b.x+s*n;for(int D=0;D<64;D++){float3 f=x+y*e;float i=1.-saturate((e-550.)/350.);i*=V(f);if(i>0.){float3 c=R*6.*Q*X(f,z,n)+S*lerp(.4,1.,U(f.y)),y=exp(-i*s*K);l+=T*c*(1.-y);T*=y;if(all(T<.01)){T=0.;break;}}e+=s;}T=l+c.xyz*T;r[f.xy]=float4(T,c.w);})SMOL";
#line 6 "C:/Users/stain/RsyncDemo/inc/clouds.h"
#line 1 "C:/Users/stain/RsyncDemo/inc/shaders/weather_shader.h"

static const char g_weather_src[] = R"SMOL(cbuffer ConstantBuffer:register(b0){row_major float4x4 f;row_major float4x4 u;row_major float4x4 l;float c;float s;float C;float z;float B;float D;float I;float R;float3 S;uint T;uint Q;uint P;float O;float N;};struct M{float3 t;float3 o;float f;};RWTexture2D<float4> r;float p(uint f){f=(f^61u^f>>16u)*9u;f=(f^f>>4u)*668265261u;f^=f>>15u;return float(f)/4294967296.;}float d(float3 f){float3 d=floor(f);f=frac(f);f=f*f*(float3(3.,3.,3.)-float3(2.,2.,2.)*f);float l=d.x+d.y*57.+113.*d.z;return lerp(lerp(lerp(p(l),p(l+1.),f.x),lerp(p(l+57.),p(l+58.),f.x),f.y),lerp(lerp(p(l+113.),p(l+114.),f.x),lerp(p(l+170.),p(l+171.),f.x),f.y),f.z);}float e(float3 f,float l){float3 p=fmod(floor(f),l);f=frac(f);f=f*f*f*(f*(f*6.-15.)+10.);float b=d(p+float3(0,0,0)),i=d(fmod(p+float3(1,0,0),l)),u=d(fmod(p+float3(0,1,0),l)),B=d(fmod(p+float3(1,1,0),l)),C=d(fmod(p+float3(0,0,1),l)),D=d(fmod(p+float3(1,0,1),l)),I=d(fmod(p+float3(0,1,1),l));l=d(fmod(p+float3(1,1,1),l));return lerp(lerp(lerp(b,i,f.x),lerp(u,B,f.x),f.y),lerp(lerp(C,D,f.x),lerp(I,l,f.x),f.y),f.z);}float b(float3 f,float l,int x){float p=0.,u=0.,d=.5;for(int r=0;r++<x;){float b=e(f*l,l);p+=b*d;u+=d;d*=.5;l*=2.;}return saturate(p/u);}[numthreads(8,8,1)]void cs_main(uint2 f:SV_DispatchThreadID){float2 l=float2(f.xy)/512.;float p=b(float3(l,1),4.,6.);p=saturate((p-.45)*4.);float u=saturate(b(float3(l+float2(.3,.7),1),2.,4.)*2.-.3);r[f.xy]=float4(p,u,0.,1.);})SMOL";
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
#line 1 "C:/Users/stain/RsyncDemo/inc/fxaa.h"

#line 3 "C:/Users/stain/RsyncDemo/inc/fxaa.h"
#line 4 "C:/Users/stain/RsyncDemo/inc/fxaa.h"
#line 1 "C:/Users/stain/RsyncDemo/inc/shaders/fxaa_shader.h"

static const char g_fxaa_src[] = R"SMOL(Texture2D<float4> f:register(t0);RWTexture2D<float4> c:register(u0);SamplerState x:register(s0);static const float b[12]={1.,1.,1.,1.,1.,1.,1.5,2.,2.,2.,2.,4.};float s(float3 x){return sqrt(dot(x,float3(.299,.587,.114)));}float l(float2 z){return s(f.SampleLevel(x,z,0).xyz);}[numthreads(8,8,1)]void cs_main(uint3 m:SV_DispatchThreadID){uint z,i;f.GetDimensions(z,i);float2 r=1/float2(z,i);const float2 a=(float2(m.xy)+.5)*r;const float3 y=f.SampleLevel(x,a,0).xyz;const float D=s(y),u=s(f.SampleLevel(x,a,0,int2(0,-1)).xyz),G=s(f.SampleLevel(x,a,0,int2(0,1)).xyz),S=s(f.SampleLevel(x,a,0,int2(-1,0)).xyz),I=s(f.SampleLevel(x,a,0,int2(1,0)).xyz),K=max(D,max(max(u,G),max(S,I))),d=K-min(D,min(min(u,G),min(S,I)));if(d<max(.004,K*.02)){c[m.xy]=float4(y,1.);return;}const float t=s(f.SampleLevel(x,a,0,int2(-1,-1)).xyz),F=s(f.SampleLevel(x,a,0,int2(1,-1)).xyz),E=s(f.SampleLevel(x,a,0,int2(-1,1)).xyz),n=s(f.SampleLevel(x,a,0,int2(1,1)).xyz),B=u+G,A=S+I,C=t+E,H=F+n;const bool J=abs(-2.*S+C)+abs(-2.*D+B)*2.+abs(-2.*I+H)>=abs(-2.*u+(t+F))+abs(-2.*D+A)*2.+abs(-2.*G+(E+n));const float L=J?u:S,M=J?G:I,N=abs(L-D),O=abs(M-D);const bool P=N>=O;const float Q=.25*max(N,O),R=.5*((P?L:M)+D);float T=J?r.y:r.x;T=P?-T:T;const float2 U=J?float2(0.,T):float2(T,0.),V=J?float2(r.x,0.):float2(0.,r.y),W=a+U*.5;float2 X=W-V,Y=W+V;float Z=l(X)-R,_=l(Y)-R;bool e=abs(Z)>=Q,g=abs(_)>=Q;[loop]for(int p=1;p<12&&!(e&&g);p++){if(!e)X-=V*b[p],Z=l(X)-R,e=abs(Z)>=Q;if(!g)Y+=V*b[p],_=l(Y)-R,g=abs(_)>=Q;}const float h=J?a.x-X.x:a.y-X.y,j=J?Y.x-a.x:Y.y-a.y,k=h<j?Z:_,o=smoothstep(0.,1.,abs((2.*(B+A)+C+H)/12.-D)/d);c[m.xy]=float4(f.SampleLevel(x,a+U*max(k<0.!=D<R?.5-min(h,j)/(h+j):0.,o*o*.75),0).xyz,1.);})SMOL";
#line 5 "C:/Users/stain/RsyncDemo/inc/fxaa.h"

static ID3D11ComputeShader* fxaa_cs = nullptr;

static ID3D11Texture2D* fxaa_tex2d = nullptr;
static ID3D11ShaderResourceView* fxaa_srv = nullptr;
static ID3D11SamplerState* fxaa_sampler = nullptr;

template<auto& device>
void InitFXAA()
{
    using namespace TCC;

    static constexpr int2 FXAA_RES = {1920, 1080};
    CreateTexture2D<device, fxaa_tex2d>(FXAA_RES, DXGI_FORMAT_R8G8B8A8_UNORM);
    CreateSRV<device, fxaa_tex2d, fxaa_srv>();
    CreateSamplerState<device, fxaa_sampler, D3D11_TEXTURE_ADDRESS_CLAMP>();
    CreateComputeShader<device, fxaa_cs, g_fxaa_src>();
}

template<auto& context, auto& backbuffer, auto& output_uav>
void DrawFXAA()
{
    context->OMSetRenderTargets(0, nullptr, nullptr);
    context->CopyResource(fxaa_tex2d, backbuffer);
    context->CSSetUnorderedAccessViews(0, 1, &output_uav, nullptr);
    context->CSSetShaderResources(0, 1, &fxaa_srv);
    context->CSSetSamplers(0, 1, &fxaa_sampler);
    context->CSSetShader(fxaa_cs, nullptr, 0);
    context->Dispatch(1920 / 8, 1080 / 8, 1);
    ID3D11UnorderedAccessView* null_uav = nullptr;
    context->CSSetUnorderedAccessViews(0, 1, &null_uav, nullptr);
}
#line 11 "C:/Users/stain/RsyncDemo/src/main.cpp"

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
    InitFXAA<device>();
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

        DrawFXAA<context, backbuffer, uav>();

        // text render pass
        DrawTextQuad<context, rtv, dsv, sampler_state>();

        swapchain->Present(1, 0);
    }
    Audio_Destroy();
}

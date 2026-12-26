#include "smol_math.h"
#include "math.h"
#include "string.h"
#include "intrin.h"

float sqrt_float(const float x) {
	return (float)::sqrt(x);
}

float rsqrtf(const float x) {
	return 1.0f / sqrt_float(x);
}

float length(const float2& v) {
	return sqrt_float(dot(v,v));
}

float length(const float3& v) {
	return sqrt_float(dot(v,v));
}

float length(const float4& v) {
	return sqrt_float(dot(v,v));
}

// Matrices
// https://github.com/ConspiracyHu/apEx-public/blob/main/Bedrock/BaseLib/

static float4 cross( const float4 &v1, const float4 &v2, const float4 &v3 )
{
	return float4(
		v1.y*( v2.z*v3.w - v3.z*v2.w ) - v1.z*( v2.y*v3.w - v3.y*v2.w ) + v1.w*( v2.y*v3.z - v2.z*v3.y ),
		-( v1.x*( v2.z*v3.w - v3.z*v2.w ) - v1.z*( v2.x*v3.w - v3.x*v2.w ) + v1.w*( v2.x*v3.z - v3.x*v2.z ) ),
		v1.x*( v2.y*v3.w - v3.y*v2.w ) - v1.y*( v2.x*v3.w - v3.x*v2.w ) + v1.w*( v2.x*v3.y - v3.x*v2.y ),
		-( v1.x*( v2.y*v3.z - v3.y*v2.z ) - v1.y*( v2.x*v3.z - v3.x*v2.z ) + v1.z*( v2.x*v3.y - v3.x*v2.y ) ) );
}

float2x2 float2x2::Inverted() const
{
	f32 det = ( _11*_22 ) - ( _12*_21 );
	return float2x2( _22, -_12, -_21, _11 ) / det;
}

void float2x2::Invert()
{
	*this = Inverted();
}

float2 float2x2::Apply( const float2 &v ) const
{
	return float2( _11 * v.x + _21 * v.y,
	               _12 * v.x + _22 * v.y );
}

float2x2 &float2x2::SetIdentity()
{
	_11 = _22 = 1;
	_21 = _12 = 0;
	return *this;
}

float2x2 float2x2::Transposed() const
{
	return float2x2( _11, _21,
	                 _12, _22 );
}

void float2x2::Transpose()
{
	*this = Transposed();
}

float2x2::operator const f32*( ) const
{
	return (const f32*)&_11;
}

float2x2::operator f32*( )
{
	return &_11;
}

f32 float2x2::operator()( u32 Row, u32 Col ) const
{
	return m[ Row & 1 ][ Col & 1 ];
}

f32 &float2x2::operator()( u32 Row, u32 Col )
{
	return m[ Row & 1 ][ Col & 1 ];
}

float2x2::float2x2( f32 f11, f32 f12, f32 f21, f32 f22 )
{
	_11 = f11; _12 = f12;
	_21 = f21; _22 = f22;
}

float2x2::float2x2( const f32 *f )
{
	if ( !f ) return;
	memcpy( &_11, f, 4 * sizeof( f32 ) );
}

float2x2::float2x2( const float2x2 &mx )
{
	memcpy( &_11, &mx._11, 4 * sizeof( f32 ) );
}

float2x2 &float2x2::operator*= ( const float2x2 &mat )
{
	return *this = ( *this )*mat;
}

float2x2 &float2x2::operator+= ( const float2x2 &mat )
{
	_11 += mat._11; _12 += mat._12;
	_21 += mat._21; _22 += mat._22;
	return *this;
}

float2x2 &float2x2::operator-= ( const float2x2 &mat )
{
	_11 -= mat._11; _12 -= mat._12;
	_21 -= mat._21; _22 -= mat._22;
	return *this;
}

float2x2 &float2x2::operator*= ( const f32 f )
{
	_11 *= f; _12 *= f;
	_21 *= f; _22 *= f;
	return *this;
}

float2x2 &float2x2::operator/= ( const f32 f )
{
	f32 fInv = 1.0f / f;
	_11 *= fInv; _12 *= fInv;
	_21 *= fInv; _22 *= fInv;
	return *this;
}

float2x2 float2x2::operator+ () const
{
	return *this;
}

float2x2 float2x2::operator- () const
{
	return float2x2( -_11, -_12,
	                 -_21, -_22 );
}

float2x2 float2x2::operator *( const float2x2& mat ) const
{
	float2x2 matT;
	for ( int i = 0; i < 2; i++ )
		for ( int j = 0; j < 2; j++ )
			matT.m[ i ][ j ] = m[ i ][ 0 ] * mat.m[ 0 ][ j ] + m[ i ][ 1 ] * mat.m[ 1 ][ j ];
	return matT;
}

float2x2 float2x2::operator +( const float2x2& mat ) const
{
	return float2x2( _11 + mat._11, _12 + mat._12,
	                 _21 + mat._21, _22 + mat._22 );
}

float2x2 float2x2::operator -( const float2x2& mat ) const
{
	return float2x2( _11 - mat._11, _12 - mat._12,
	                 _21 - mat._21, _22 - mat._22 );
}

float2x2 float2x2::operator *( const f32 f ) const
{
	return float2x2( _11 * f, _12 * f,
	                 _21 * f, _22 * f );
}

float2x2 float2x2::operator /( const f32 f ) const
{
	f32 fInv = 1.0f / f;
	return float2x2( _11 * fInv, _12 * fInv,
	                 _21 * fInv, _22 * fInv );
}

float2x2 operator *( const f32 f, const float2x2& mat )
{
	return float2x2( f * mat._11, f * mat._12,
	                 f * mat._21, f * mat._22 );
}

bool float2x2::operator ==( const float2x2& mat ) const
{
	return 0 == memcmp( &_11, &mat._11, 4 * sizeof( f32 ) );
}

bool float2x2::operator !=( const float2x2& mat ) const
{
	return 0 != memcmp( &_11, &mat._11, 4 * sizeof( f32 ) );
}

float3 float3x3::Apply( const float3 &v ) const
{
	return float3( _11 * v.x + _21 * v.y + _31 * v.z,
	               _12 * v.x + _22 * v.y + _32 * v.z,
	               _13 * v.x + _23 * v.y + _33 * v.z );
}

float3x3 &float3x3::SetIdentity()
{
	_11 = _22 = _33 = 1;
	_21 = _31 = _12 = _32 = _13 = _23 = 0;
	return *this;
}

float3x3 float3x3::Transposed() const
{
	return float3x3( _11, _21, _31,
	                 _12, _22, _32,
	                 _13, _23, _33 );
}

void float3x3::Transpose()
{
	*this = Transposed();
}

float3x3::float3x3( f32 f11, f32 f12, f32 f13, f32 f21, f32 f22, f32 f23, f32 f31, f32 f32_, f32 f33 )
{
	_11 = f11; _12 = f12; _13 = f13;
	_21 = f21; _22 = f22; _23 = f23;
	_31 = f31; _32 = f32_; _33 = f33;
}

float3x3::float3x3( const f32 *f )
{
	if ( !f ) return;
	memcpy( &_11, f, 9 * sizeof( f32 ) );
}

float3x3::float3x3( const float3x3 &mx )
{
	memcpy( &_11, &mx._11, 9 * sizeof( f32 ) );
}

f32 &float3x3::operator() ( u32 Row, u32 Col )
{
	return m[ Row % 3 ][ Col % 3 ];
}

f32 float3x3::operator() ( u32 Row, u32 Col ) const
{
	return m[ Row % 3 ][ Col % 3 ];
}

float3x3::operator f32*( )
{
	return &_11;
}

float3x3::operator const f32*( ) const
{
	return (const f32*)&_11;
}

float3x3 &float3x3::operator*= ( const float3x3 &mat )
{
	return *this = ( *this )*mat;
}

float3x3 &float3x3::operator+= ( const float3x3 &mat )
{
	_11 += mat._11; _12 += mat._12; _13 += mat._13;
	_21 += mat._21; _22 += mat._22; _23 += mat._23;
	_31 += mat._31; _32 += mat._32; _33 += mat._33;
	return *this;
}

float3x3 &float3x3::operator-= ( const float3x3 &mat )
{
	_11 -= mat._11; _12 -= mat._12; _13 -= mat._13;
	_21 -= mat._21; _22 -= mat._22; _23 -= mat._23;
	_31 -= mat._31; _32 -= mat._32; _33 -= mat._33;
	return *this;
}

float3x3 &float3x3::operator*= ( const f32 f )
{
	_11 *= f; _12 *= f; _13 *= f;
	_21 *= f; _22 *= f; _23 *= f;
	_31 *= f; _32 *= f; _33 *= f;
	return *this;
}

float3x3 &float3x3::operator/= ( const f32 f )
{
	f32 fInv = 1.0f / f;
	_11 *= fInv; _12 *= fInv; _13 *= fInv;
	_21 *= fInv; _22 *= fInv; _23 *= fInv;
	_31 *= fInv; _32 *= fInv; _33 *= fInv;
	return *this;
}

float3x3 float3x3::operator+ () const
{
	return *this;
}

float3x3 float3x3::operator- () const
{
	return float3x3( -_11, -_12, -_13,
	                 -_21, -_22, -_23,
	                 -_31, -_32, -_33 );
}

float3x3 float3x3::operator *( const float3x3& mat ) const
{
	float3x3 matT;
	for ( int i = 0; i < 3; i++ )
		for ( int j = 0; j < 3; j++ )
			matT.m[ i ][ j ] = m[ i ][ 0 ] * mat.m[ 0 ][ j ] + m[ i ][ 1 ] * mat.m[ 1 ][ j ] + m[ i ][ 2 ] * mat.m[ 2 ][ j ];
	return matT;
}

float3x3 float3x3::operator +( const float3x3& mat ) const
{
	return float3x3( _11 + mat._11, _12 + mat._12, _13 + mat._13,
	                 _21 + mat._21, _22 + mat._22, _23 + mat._23,
	                 _31 + mat._31, _32 + mat._32, _33 + mat._33 );
}

float3x3 float3x3::operator -( const float3x3& mat ) const
{
	return float3x3( _11 - mat._11, _12 - mat._12, _13 - mat._13,
	                 _21 - mat._21, _22 - mat._22, _23 - mat._23,
	                 _31 - mat._31, _32 - mat._32, _33 - mat._33 );
}

float3x3 float3x3::operator *( const f32 f ) const
{
	return float3x3( _11 * f, _12 * f, _13 * f,
	                 _21 * f, _22 * f, _23 * f,
	                 _31 * f, _32 * f, _33 * f );
}

float3x3 float3x3::operator /( const f32 f ) const
{
	f32 fInv = 1.0f / f;
	return float3x3( _11 * fInv, _12 * fInv, _13 * fInv,
	                 _21 * fInv, _22 * fInv, _23 * fInv,
	                 _31 * fInv, _32 * fInv, _33 * fInv );
}

float3x3 operator *( const f32 f, const float3x3& mat )
{
	return float3x3( f * mat._11, f * mat._12, f * mat._13,
	                 f * mat._21, f * mat._22, f * mat._23,
	                 f * mat._31, f * mat._32, f * mat._33 );
}

bool float3x3::operator ==( const float3x3& mat ) const
{
	return 0 == memcmp( &_11, &mat._11, 9 * sizeof( f32 ) );
}

bool float3x3::operator !=( const float3x3& mat ) const
{
	return 0 != memcmp( &_11, &mat._11, 9 * sizeof( f32 ) );
}

float3 float4x4::GetScaling() const
{
	return float3( length( float3( Row( 0 ) ) ),
	               length( float3( Row( 1 ) ) ),
	               length( float3( Row( 2 ) ) ) );
}

float3 float4x4::GetTranslation() const
{
	return float3( Row( 3 ) );
}

float4x4 float4x4::Scaling( const float3 &v )
{
	float4x4 mx;
	mx.SetIdentity();
	mx._11 = v.x;
	mx._22 = v.y;
	mx._33 = v.z;
	return mx;
}

float4x4 float4x4::Translation( const float3 &v )
{
	float4x4 mx;
	mx.SetIdentity();
	mx._41 = v.x;
	mx._42 = v.y;
	mx._43 = v.z;
	return mx;
}

void float4x4::SetPerspectiveFovRH( const f32 fovy, const f32 aspect, const f32 zn, const f32 zf )
{
	SetIdentity();
	double bs = (double)fovy / 2.0;
	_11 = 1.0f / ( aspect*(f32)tan( bs ) );
	_22 = 1.0f / (f32)tan( bs );
	_33 = zf / ( zn - zf );
	_34 = -1.0f;
	_43 = ( zf*zn ) / ( zn - zf );
	_44 = 0.0f;
}

void float4x4::SetOrthoRH( const f32 w, const f32 h, const f32 zn, const f32 zf )
{
	SetIdentity();
	_11 = 2.0f / w;
	_22 = 2.0f / h;
	_33 = 1.0f / ( zn - zf );
	_43 = zn / ( zn - zf );
}

void float4x4::SetOrthoLH( const f32 w, const f32 h, const f32 zn, const f32 zf )
{
	SetIdentity();
	_11 = 2.0f / w;
	_22 = 2.0f / h;
	_33 = 1.0f / ( zf - zn );
	_43 = zn / ( zn - zf );
}

void float4x4::SetLookAtRH( const float3 &Eye, const float3 &Target, const float3 &Up )
{
	float3 Z = normalize( Target - Eye );
	float3 X = cross( Up, Z );
	float3 Y = normalize( cross( Z, X ) );
	X = normalize( X );

	_11 = -X.x;
	_21 = -X.y;
	_31 = -X.z;
	_41 = dot( X, Eye );
	_12 = Y.x;
	_22 = Y.y;
	_32 = Y.z;
	_42 = -dot( Y, Eye );
	_13 = -Z.x;
	_23 = -Z.y;
	_33 = -Z.z;
	_43 = dot( Z, Eye );
	_14 = 0.0f;
	_24 = 0.0f;
	_34 = 0.0f;
	_44 = 1.0f;
}

void float4x4::SetLookAtLH( const float3 &Eye, const float3 &Target, const float3 &Up )
{
	float3 Z = normalize( Target - Eye );
	float3 X = cross( Up, Z );
	float3 Y = normalize( cross( Z, X ) );
	X = normalize( X );

	_11 = X.x;
	_21 = X.y;
	_31 = X.z;
	_41 = -dot( X, Eye );
	_12 = Y.x;
	_22 = Y.y;
	_32 = Y.z;
	_42 = -dot( Y, Eye );
	_13 = Z.x;
	_23 = Z.y;
	_33 = Z.z;
	_43 = -dot( Z, Eye );
	_14 = 0.0f;
	_24 = 0.0f;
	_34 = 0.0f;
	_44 = 1.0f;
}

float4x4 float4x4::Inverted() const
{
	float4x4 out;
	float4 vec[ 3 ] = { 0.0f, 0.0f, 0.0f };

	f32 det = Determinant();

	for ( int i = 0; i < 4; i++ )
	{
		for ( int j = 0; j < 4; j++ )
			if ( i != j )
				vec[ j > i ? j - 1 : j ] = Row( j );

		float4 v = cross( vec[ 0 ], vec[ 1 ], vec[ 2 ] )*float4( (f32)::pow( -1.0, i ) / det );

		out.m[ 0 ][ i ] = v.x;
		out.m[ 1 ][ i ] = v.y;
		out.m[ 2 ][ i ] = v.z;
		out.m[ 3 ][ i ] = v.w;
	}

	return out;
}

void float4x4::Invert()
{
	*this = Inverted();
}

f32 float4x4::Determinant() const
{
	return -dot( Col( 3 ), cross( Col( 0 ), Col( 1 ), Col( 2 ) ) );
}

float4 float4x4::Apply( const float4 &v ) const
{
	return float4( _11*v.x + _21*v.y + _31*v.z + _41*v.w,
	               _12*v.x + _22*v.y + _32*v.z + _42*v.w,
	               _13*v.x + _23*v.y + _33*v.z + _43*v.w,
	               _14*v.x + _24*v.y + _34*v.z + _44*v.w );
}

float4 float4x4::Apply( const float3 &v ) const
{
	return float4( _11*v.x + _21*v.y + _31*v.z + _41,
	               _12*v.x + _22*v.y + _32*v.z + _42,
	               _13*v.x + _23*v.y + _33*v.z + _43,
	               _14*v.x + _24*v.y + _34*v.z + _44 );
}

float4x4 &float4x4::SetIdentity()
{
	_11 = _22 = _33 = _44 = 1;
	_21 = _31 = _41 = _12 = _32 = _42 = _13 = _23 = _43 = _14 = _24 = _34 = 0;
	return *this;
}

float4x4 float4x4::Transposed() const
{
	return float4x4( _11, _21, _31, _41,
	                 _12, _22, _32, _42,
	                 _13, _23, _33, _43,
	                 _14, _24, _34, _44 );
}

void float4x4::Transpose()
{
	*this = Transposed();
}

float4x4::float4x4( f32 f11, f32 f12, f32 f13, f32 f14, f32 f21, f32 f22, f32 f23, f32 f24, f32 f31, f32 f32_, f32 f33, f32 f34, f32 f41, f32 f42, f32 f43, f32 f44 )
{
	_11 = f11; _12 = f12; _13 = f13; _14 = f14;
	_21 = f21; _22 = f22; _23 = f23; _24 = f24;
	_31 = f31; _32 = f32_; _33 = f33; _34 = f34;
	_41 = f41; _42 = f42; _43 = f43; _44 = f44;
}

float4x4::float4x4( const f32 *f )
{
	if ( !f ) return;
	::memcpy( &_11, f, 16 * sizeof( f32 ) );
}

float4x4::float4x4( const float4x4 &mx )
{
	::memcpy( &_11, &mx._11, 16 * sizeof( f32 ) );
}

f32 &float4x4::operator() ( u32 Row, u32 Col )
{
	return m[ Row & 3 ][ Col & 3 ];
}

f32 float4x4::operator() ( u32 Row, u32 Col ) const
{
	return m[ Row & 3 ][ Col & 3 ];
}

float4x4::operator f32*( )
{
	return &_11;
}

float4x4::operator const f32*( ) const
{
	return (const f32*)&_11;
}

float4 float4x4::Row( int x ) const
{
	return float4( m[ x & 3 ][ 0 ], m[ x & 3 ][ 1 ], m[ x & 3 ][ 2 ], m[ x & 3 ][ 3 ] );
}

float4 float4x4::Col( int x ) const
{
	return float4( m[ 0 ][ x & 3 ], m[ 1 ][ x & 3 ], m[ 2 ][ x & 3 ], m[ 3 ][ x & 3 ] );
}

float4x4 &float4x4::operator*= ( const float4x4 &mat )
{
	return *this = ( *this )*mat;
}

float4x4 &float4x4::operator+= ( const float4x4 &mat )
{
	_11 += mat._11; _12 += mat._12; _13 += mat._13; _14 += mat._14;
	_21 += mat._21; _22 += mat._22; _23 += mat._23; _24 += mat._24;
	_31 += mat._31; _32 += mat._32; _33 += mat._33; _34 += mat._34;
	_41 += mat._41; _42 += mat._42; _43 += mat._43; _44 += mat._44;
	return *this;
}

float4x4 &float4x4::operator-= ( const float4x4 &mat )
{
	_11 -= mat._11; _12 -= mat._12; _13 -= mat._13; _14 -= mat._14;
	_21 -= mat._21; _22 -= mat._22; _23 -= mat._23; _24 -= mat._24;
	_31 -= mat._31; _32 -= mat._32; _33 -= mat._33; _34 -= mat._34;
	_41 -= mat._41; _42 -= mat._42; _43 -= mat._43; _44 -= mat._44;
	return *this;
}

float4x4 &float4x4::operator*= ( const f32 f )
{
	_11 *= f; _12 *= f; _13 *= f; _14 *= f;
	_21 *= f; _22 *= f; _23 *= f; _24 *= f;
	_31 *= f; _32 *= f; _33 *= f; _34 *= f;
	_41 *= f; _42 *= f; _43 *= f; _44 *= f;
	return *this;
}

float4x4 &float4x4::operator/= ( const f32 f )
{
	f32 fInv = 1.0f / f;
	_11 *= fInv; _12 *= fInv; _13 *= fInv; _14 *= fInv;
	_21 *= fInv; _22 *= fInv; _23 *= fInv; _24 *= fInv;
	_31 *= fInv; _32 *= fInv; _33 *= fInv; _34 *= fInv;
	_41 *= fInv; _42 *= fInv; _43 *= fInv; _44 *= fInv;
	return *this;
}

float4x4 float4x4::operator+ () const
{
	return *this;
}

float4x4 float4x4::operator- () const
{
	return float4x4( -_11, -_12, -_13, -_14,
	                 -_21, -_22, -_23, -_24,
	                 -_31, -_32, -_33, -_34,
	                 -_41, -_42, -_43, -_44 );
}

float4x4 float4x4::operator *( const float4x4& mat ) const
{
	float4x4 matT;
	for ( int i = 0; i < 4; i++ )
		for ( int j = 0; j < 4; j++ )
			matT.m[ i ][ j ] = m[ i ][ 0 ] * mat.m[ 0 ][ j ] + m[ i ][ 1 ] * mat.m[ 1 ][ j ] + m[ i ][ 2 ] * mat.m[ 2 ][ j ] + m[ i ][ 3 ] * mat.m[ 3 ][ j ];
	return matT;
}

float4x4 float4x4::operator +( const float4x4& mat ) const
{
	return float4x4( _11 + mat._11, _12 + mat._12, _13 + mat._13, _14 + mat._14,
	                 _21 + mat._21, _22 + mat._22, _23 + mat._23, _24 + mat._24,
	                 _31 + mat._31, _32 + mat._32, _33 + mat._33, _34 + mat._34,
	                 _41 + mat._41, _42 + mat._42, _43 + mat._43, _44 + mat._44 );
}

float4x4 float4x4::operator -( const float4x4& mat ) const
{
	return float4x4( _11 - mat._11, _12 - mat._12, _13 - mat._13, _14 - mat._14,
	                 _21 - mat._21, _22 - mat._22, _23 - mat._23, _24 - mat._24,
	                 _31 - mat._31, _32 - mat._32, _33 - mat._33, _34 - mat._34,
	                 _41 - mat._41, _42 - mat._42, _43 - mat._43, _44 - mat._44 );
}

float4x4 float4x4::operator *( const f32 f ) const
{
	return float4x4( _11 * f, _12 * f, _13 * f, _14 * f,
	                 _21 * f, _22 * f, _23 * f, _24 * f,
	                 _31 * f, _32 * f, _33 * f, _34 * f,
	                 _41 * f, _42 * f, _43 * f, _44 * f );
}

float4x4 float4x4::operator /( const f32 f ) const
{
	f32 fInv = 1.0f / f;
	return float4x4( _11 * fInv, _12 * fInv, _13 * fInv, _14 * fInv,
	                 _21 * fInv, _22 * fInv, _23 * fInv, _24 * fInv,
	                 _31 * fInv, _32 * fInv, _33 * fInv, _34 * fInv,
	                 _41 * fInv, _42 * fInv, _43 * fInv, _44 * fInv );
}

float4x4 operator *( const f32 f, const float4x4& mat )
{
	return float4x4( f * mat._11, f * mat._12, f * mat._13, f * mat._14,
	                 f * mat._21, f * mat._22, f * mat._23, f * mat._24,
	                 f * mat._31, f * mat._32, f * mat._33, f * mat._34,
	                 f * mat._41, f * mat._42, f * mat._43, f * mat._44 );
}

bool float4x4::operator ==( const float4x4& mat ) const
{
	return 0 == memcmp( &_11, &mat._11, 16 * sizeof( f32 ) );
}

bool float4x4::operator !=( const float4x4& mat ) const
{
	return 0 != memcmp( &_11, &mat._11, 16 * sizeof( f32 ) );
}

float3 Camera::GetForward() const {
    return normalize( float3( (float)cos( Pitch ) * (float)sin( Yaw ), (float)sin( Pitch ), (float)cos( Pitch ) * (float)cos( Yaw ) ) );
}

float3 floor3(const float3& v) {
	return {
		(float)floor(double(v.x)),
		(float)floor(double(v.y)),
		(float)floor(double(v.z))
	};
}

float3 fmod3(const float3& v, float y) {
	return {
		(float)fmod(double(v.x), double(y)),
		(float)fmod(double(v.y), double(y)),
		(float)fmod(double(v.z), double(y)),
	};
}

float hash(float n) {
	float sin_thing = (float)sin(double(n + 1.951f));
	return frac(sin_thing * 43758.5453f);
}

float noise(const float3& x) {
	float3 p = floor3(x);
	float3 f = frac(x);

	f = f * f * (float3(3.f) - float3(2.f) * f);
	float n = p.x + p.y * 57.0f + 113.0f * p.z;
	return lerp(
		lerp(
			lerp(hash(n + 0.0f), hash(n + 1.0f), f.x),
			lerp(hash(n + 57.0f), hash(n + 58.0f), f.x),
			f.y),
		lerp(
			lerp(hash(n + 113.0f), hash(n + 114.0f), f.x),
			lerp(hash(n + 170.0f), hash(n + 171.0f), f.x),
			f.y),
		f.z);
}

float worley_noise(const float3& p, float cell_count) {
	const float3 p_cell = p * cell_count;
	const float3 floor_p_cell = floor3(p_cell);
	float d = 1.0e10;
	for (int xo = -1; xo <= 1; xo++)
	{
		for (int yo = -1; yo <= 1; yo++)
		{
			for (int zo = -1; zo <= 1; zo++)
			{
				float3 tp = floor_p_cell + float3(xo, yo, zo);

				tp = p_cell - tp - noise(fmod3(tp, cell_count / 1));

				d = minf(d, dot(tp, tp));
			}
		}
	}
	d = minf(d, 1.0f);
	d = maxf(d, 0.0f);
	return d;
}

// from my own shit https://github.com/lexULL/cloud9/blob/0a6edc4a9f0cf5c3c0ce5a9a40617cd463d054cc/shaders/worley-texture3d.hlsl#L54
// although probably @stdlynn helped me with that (i dont remember anymore) so credits to her anyway
float perlin_tile(const float3& p, float freq) {
	float3 pee = fmod3(floor3(p), freq);
	float3 poo = frac(pee);
	float3 f = fade(poo);
	float n000 = noise(pee + float3(0,0,0));
    float n100 = noise(fmod3(pee + float3(1,0,0), freq));
    float n010 = noise(fmod3(pee + float3(0,1,0), freq));
    float n110 = noise(fmod3(pee + float3(1,1,0), freq));
    float n001 = noise(fmod3(pee + float3(0,0,1), freq));
    float n101 = noise(fmod3(pee + float3(1,0,1), freq));
    float n011 = noise(fmod3(pee + float3(0,1,1), freq));
    float n111 = noise(fmod3(pee + float3(1,1,1), freq));
	return lerp(
        lerp(lerp(n000,n100,f.x), lerp(n010,n110,f.x), f.y),
        lerp(lerp(n001,n101,f.x), lerp(n011,n111,f.x), f.y),
        f.z
    );
}

float perlin_noise(const float3& p_in, float freq, int octave_count) {
	static constexpr float octave_freq_factor = 2.f; // SMOL_TODO: tweak this or smth
	float sum = 0.f, weight_sum = 0.f, weight = .5f;
	for(int oct = 0; oct < octave_count; oct++) {
		float val = perlin_tile(p_in * freq, freq);
		sum += val * weight;
		weight_sum += weight;
		weight *= weight;
		freq *= octave_freq_factor;
	}
	return clamp(sum / weight_sum, 0.f, 1.f);
}

// From DirectXMath
u16 ConvertFloatToHalf(float v) {
	u32 Result;

    auto IValue = reinterpret_cast<u32*>(&v)[0];
    u32 Sign = (IValue & 0x80000000U) >> 16U;
    IValue = IValue & 0x7FFFFFFFU;      // Hack off the sign
    if (IValue >= 0x47800000 /*e+16*/)
    {
        // The number is too large to be represented as a half. Return infinity or NaN
        Result = 0x7C00U | ((IValue > 0x7F800000) ? (0x200 | ((IValue >> 13U) & 0x3FFU)) : 0U);
    }
    else if (IValue <= 0x33000000U /*e-25*/)
    {
        Result = 0;
    }
    else if (IValue < 0x38800000U /*e-14*/)
    {
        // The number is too small to be represented as a normalized half.
        // Convert it to a denormalized value.
        u32 Shift = 125U - (IValue >> 23U);
        IValue = 0x800000U | (IValue & 0x7FFFFFU);
        Result = IValue >> (Shift + 1);
        u32 s = (IValue & ((1U << Shift) - 1)) != 0;
        Result += (Result | s) & ((IValue >> Shift) & 1U);
    }
    else
    {
        // Rebias the exponent to represent the value as a normalized half.
        IValue += 0xC8000000U;
        Result = ((IValue + 0x0FFFU + ((IValue >> 13U) & 1U)) >> 13U) & 0x7FFFU;
    }
    return Result | Sign;
}
#pragma once

#include <math.h>

class Vector3
{
	// 教科書P.64参照(ゲーム3D数学)
public:
	float x;
	float y;
	float z;

public:
	// コンストラクタ
	Vector3() {}

	// コピーコンストラクタ
	Vector3(const Vector3& a) : x(a.x), y(a.y), z(a.z) {}

	// 3つの値で作成する
	Vector3(float nx, float ny, float nz) : x(nx), y(ny), z(nz) {}

	// 標準的なオブジェクトの保守

	// 代入(Cの慣習に従い値への参照を返す)
	Vector3& operator=(const Vector3& a)
	{
		x = a.x;
		y = a.y;
		z = a.z;

		return *this;
	}

	// 等しさのチェック
	bool operator==(const Vector3& a) const
	{
		return x == a.x && y == a.y && z == a.z;
	}

	bool operator!=(const Vector3& a) const
	{
		return x != a.x || y != a.y || z != a.z;
	}

// ベクトル操作

	// ベクトルを0に設定する
	void Zero(){ x = y = z = 0.0f; }

	// 単項式のマイナスは反転したベクトルを返す
	Vector3 operator-() const 
	{ 
		return Vector3(-x, -y, -z);
	}

	// 二単項式の+と-はベクトルの加算し、減算する
	Vector3 operator+(const Vector3& a) const
	{ 
		return Vector3(x + a.x, y + a.y, z + a.z);
	}
	Vector3 operator-(const Vector3& a) const 
	{ 
		return Vector3(x - a.x, y - a.y, z - a.z);
	}

	// スカラーによる乗算と除算
	Vector3 operator*(float a) const 
	{ 
		return Vector3(x * a, y * a, z * a);
	}
	Vector3 operator/(float a) const 
	{ 
		float oneOverS = 1.0f / a;
		// 注意:ここではゼロ除算のチェックはしていない
		return Vector3(x * oneOverS, y * oneOverS, z * oneOverS); 
	}

	// Cの表記法に準拠する貯めの
	// 組み合わせ代入演算
	Vector3& operator+=(const Vector3& a){
		x += a.x; y += a.y; z += a.z;
		return *this;
	}

	Vector3& operator-=(const Vector3& a){
		x -= a.x; y -= a.y; z -= a.z;
		return *this;
	}

	Vector3& operator*=(float a){
		x *= a; y *= a; z *= a;
		return *this;
	}

	Vector3& operator/=(float a){
		float oneOverA = 1.0f / a;
		x *= oneOverA; y *= oneOverA; z *= oneOverA;
		return *this;
	}

	// ベクトルを正規化する
	void Normalize()
	{
		float magSq = x * x + y * y + z * z;

		if(magSq > 0.0f){// 0除算をチェックする
			float oneOverMag = 1.0f / sqrtf(magSq);
			x *= oneOverMag;
			y *= oneOverMag;
			z *= oneOverMag;
		}
	}

	// 長さ
	float length() const { 
		return sqrtf(x * x + y * y + z * z); 
	}

	// ベクトルの内積
	// 標準記号をこれにオーバーロードする
	float operator*(const Vector3& a) const { 
		return x * a.x + y * a.y + z * a.z; 
	}

	// 外積
	static Vector3 cross(Vector3& a, Vector3& b)
	{
		return Vector3(a.y * b.z - a.z * b.y,
						a.z * b.x - a.x * b.z,
						a.x * b.y - a.y * b.x);
	}

};

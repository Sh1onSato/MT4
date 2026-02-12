#pragma once
#include <Novice.h>
#define _USE_MATH_DEFINES
#include <cmath>
#include <assert.h>
struct Vector3 {
	float x, y, z;
	Vector3 operator+(const Vector3& other) const {
		return Vector3(x + other.x, y + other.y, z + other.z);
	}
	Vector3 operator-(const Vector3& other) const {
		return Vector3(x - other.x, y - other.y, z - other.z);
	}
	Vector3 operator*(float scalar) const {
		return Vector3(x * scalar, y * scalar, z * scalar);
	}
	float operator*(const Vector3& other) const {
		return x * other.x + y * other.y + z * other.z;
	}
	Vector3 operator/(float scalar) const {
		return Vector3(x / scalar, y / scalar, z / scalar);
	}
	Vector3 operator-() const {
		return Vector3(-x, -y, -z);
	}
};

struct Matrix4x4 {
	float m[4][4];
	Matrix4x4 operator+(const Matrix4x4& other) const {
		Matrix4x4 result;
		for (int i = 0; i < 4; ++i) {
			for (int j = 0; j < 4; ++j) {
				result.m[i][j] = m[i][j] + other.m[i][j];
			}
		}
		return result;
	}

	Matrix4x4 operator-(const Matrix4x4& other) const {
		Matrix4x4 result;
		for (int i = 0; i < 4; ++i) {
			for (int j = 0; j < 4; ++j) {
				result.m[i][j] = m[i][j] - other.m[i][j];
			}
		}
		return result;
	}

	Matrix4x4 operator*(const Matrix4x4& other) const {
		Matrix4x4 result;
		for (int i = 0; i < 4; ++i) {
			for (int j = 0; j < 4; ++j) {
				result.m[i][j] = 0.0f;
				for (int k = 0; k < 4; ++k) {
					result.m[i][j] += m[i][k] * other.m[k][j];
				}
			}
		}
		return result;
	}
};

struct Sphere {
	Vector3 center;
	float radius;
	int	color;
};

struct Segment {
	Vector3 origin;
	Vector3 diff;
	uint32_t color;
};

struct Plane {
	Vector3 normal;
	float distance;
	uint32_t color;
};
struct PlaneSegmentCollisionInfo {
	bool hit;
	Vector3 hitPoint;
	float t;
};

struct Triangle {
	Vector3 vertices[3];
	uint32_t color;
};

struct AABB {
	Vector3 min;
	Vector3 max;
	uint32_t color;
};

	struct Quaternion {
		float x, y, z, w;

		// コンストラクタ
		Quaternion() : x(0.0f), y(0.0f), z(0.0f), w(1.0f) {}
		Quaternion(float x, float y, float z, float w) : x(x), y(y), z(z), w(w) {}

		// 加算
		Quaternion operator+(const Quaternion& other) const {
			return Quaternion(x + other.x, y + other.y, z + other.z, w + other.w);
		}
		// 減算
		Quaternion operator-(const Quaternion& other) const {
			return Quaternion(x - other.x, y - other.y, z - other.z, w - other.w);
		}
		// スカラー倍
		Quaternion operator*(float scalar) const {
			return Quaternion(x * scalar, y * scalar, z * scalar, w * scalar);
		}
	};
class Calculation{
public:
	Vector3 translate = {};
	Vector3 scale = {};
	Vector3 rotate = {};

	Matrix4x4 m1 = {};
	Matrix4x4 m2 = {};
	Matrix4x4 transformationMatrix = {};

	static const int kColumnWidth = 60;
	static const int kRowHeight = 20;
	// 加算
	Vector3 Add(const Vector3& a, const Vector3& b);
	// 減算
	Vector3 Subtract(const Vector3& a, const Vector3& b);
	// スカラー倍
	Vector3 Multiply(const Vector3& a, float b);
	// 内積
	float Dot(const Vector3& a, const Vector3& b);
	// 長さ(ノルム)
	float Length(const Vector3& a);
	// 正規化
	Vector3 Normalize(const Vector3& a);

	
	void VectorScreenPrintf(int x, int y, const Vector3& vector, const char* label);

	void QuaternionScreenPrintf(int x, int y, const Quaternion& quaternion, const char* label);


	//１.行列の加法
	Matrix4x4 Add(const Matrix4x4& a, const Matrix4x4& b);
	//２.行列の減法
	Matrix4x4 Subtract(const Matrix4x4& a, const Matrix4x4& b);
	//３.行列の積
	Matrix4x4 Multiply(const Matrix4x4& a, const Matrix4x4& b);
	//４.逆行列
	Matrix4x4 Inverse(const Matrix4x4& a);
	//５.転倒行列
	Matrix4x4 Transpose(const Matrix4x4& a);
	//６.単項行列の作成
	Matrix4x4 MakeIdentity4x4();

	Matrix4x4 MakeScaleMatrix(const Vector3& scale);

	//平行移動行列
	Matrix4x4 MakeTranslationMatrix(const Vector3& translate);

	//座標変換行列
	Vector3 Transform(const Vector3& vector,const Matrix4x4& matrix);

	//1.X軸回転行列
	Matrix4x4 MakeRotationXMatrix(float radian);
	//2.Y軸回転行列
	Matrix4x4 MakeRotationYMatrix(float radian);
	//3.Z軸回転行列
	Matrix4x4 MakeRotationZMatrix(float radian);

	// 3次元アフィン変換行列
	Matrix4x4 MakeAffineMatrix(const Vector3& scale, const Vector3& rotate, const Vector3& translate);

	//1. 遠視投影行列
	Matrix4x4 MakePerspectiveFovMatrix(float fovY, float aspectRatio, float nearClip, float farCrip);
	//2. 正射影行列
	Matrix4x4 MakeOrthographicMatrix(float left, float top, float right, float bottom, float nearClip, float farClip);
	//3. ビューポート変換行列
	Matrix4x4 MakeViewportMatrix(float left, float top, float width, float height,float minDepth,float maxDepth);

	void MatrixScreenPrintf(int x, int y, const Matrix4x4& matrix, const char* label);

	// クロス積
	Vector3 Cross(const Vector3& a, const Vector3& b);


	void DrawSphere(const Sphere& sphere, const Matrix4x4& viewProjectionMatrix, const Matrix4x4& viewportMatrix, uint32_t color);
	
	void DrawGrid(const Matrix4x4& viewProjectionMatrix, const Matrix4x4& viewportMatrix);

	Vector3 Project(const Vector3& v1, const Vector3& v2);
	
	Vector3 Closestpoint(const Vector3& point, const Segment& segment);

	bool IsCollision(const AABB& aabb, const Segment& segment);

	Vector3 Perpendicular(const Vector3& vector);

	void DrawPlane(const Plane& plane, const Matrix4x4& viewProjectionMatrix, const Matrix4x4& viewportMatrix, uint32_t color);

	PlaneSegmentCollisionInfo GetPlaneSegmentCollision(const Segment& segment, const Plane& plane);

	void DrawTriangle(const Triangle& triangle, const Matrix4x4& viewProjectionMatrix, const Matrix4x4& viewportMatrix, uint32_t color);

	void DrawAABB(const AABB& aabb, Matrix4x4& viewProjectionMatrix, Matrix4x4& viewportMatrix, uint32_t color);

	Vector3 Lerp(const Vector3& v1, const Vector3& v2, float t);

	void DrawBezier(const Vector3& controlPoint0, const Vector3& controlPoint1, const Vector3& controlPoint2, Matrix4x4& viewProjectionMatrix, Matrix4x4& viewportMatrix, uint32_t color);

	Matrix4x4 MakeRotateAxisAngle(const Vector3& axis, float angle);

	Matrix4x4 DirectionToDirection(const Vector3& from, const Vector3& to);

	// Quaternionの積
	Quaternion Multiply(const Quaternion& lhs, const Quaternion& rhs);
	// 単位Quaternionを返す
	Quaternion IdentityQuaternion();
	// 共役Quaternionを返す
	Quaternion Conjugate(const Quaternion& quaternion);
	// Quaternionのnormを返す
	float Norm(const Quaternion& quaternion);
	// 正規化されたQuaternionを返す
	Quaternion Normalize(const Quaternion& quaternion);
	// 逆Quaternionを返す
	Quaternion Inverse(const Quaternion& quaternion);

	// 任意軸回転を表すQuaternionの生成
	Quaternion MakeRotateAxisAngleQuaternion(const Vector3& axis, float angle);
	// ベクトルをQuaternionで回転させた結果のベクトルを求める
	Vector3 RotateVector(const Vector3& vector, const Quaternion& quaternion);
	// Quaternionから回転行列を求める
	Matrix4x4 MakeRotateMatrix(const Quaternion& quaternion);

	// 球面線形補間
	Quaternion Slerp(const Quaternion& q1, const Quaternion& q2, float t);
};




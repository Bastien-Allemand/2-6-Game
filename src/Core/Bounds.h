//#pragma once
//
//class Transform;
//struct Sphere
//{
//	Vector3f center = VEC3_ZERO;
//	float radius = 0;
//};
//struct Box
//{
//	Vector3f center = VEC3_ZERO;
//	Vector3f extent = VEC3_ZERO;
//};
//struct OBox
//{
//	Vector3f center = VEC3_ZERO;
//	Vector3f extent = VEC3_ZERO;
//	Vector4f Quaternion = QUAT_IDENTITY;
//};
//struct Frustum
//{
//	Vector3f origin = VEC3_ZERO;
//	Vector4f orientation = QUAT_IDENTITY;
//
//	float rightSlope = 0;
//	float leftSlope = 0;
//	float topSlope = 0;
//	float bottomSlope = 0;
//	float near_ = 0;
//	float far_ = 0;
//};
//
//class Bounds
//{
//public:
//	enum type
//	{
//		NONE,
//		SPHERE,
//		BOX,
//		OBOX,
//		FRUSTUM
//	};
//	Bounds() = default;
//
//	void BuildSphere(float _radius);
//	void BuildBox(Vector3f _extent);
//	void BuildOBox(Vector3f _extent);
//	void BuildFrustum(Matrix _perspectiveFovLH);
//
//	void UpdateBound(Transform* _transform);
//
//	bool InterSect(Bounds* _otherBound);
//
//	type m_type = NONE;
//
//	Sphere* m_sphere = nullptr;
//	Box* m_box = nullptr;
//	OBox* m_oBox = nullptr;
//	Frustum* m_frustum = nullptr;
//private:
//
//	void UpdateFrustum(Transform* _transform);
//
//	bool SphereSphere(Bounds* _otherBound);
//	bool SphereBox(Bounds* _otherBound);
//	bool SphereOBox(Bounds* _otherBound);
//	bool SphereFrustum(Bounds* _otherBound);
//
//	bool BoxSphere(Bounds* _otherBound);
//	bool BoxBox(Bounds* _otherBound);
//	bool BoxOBox(Bounds* _otherBound);
//	bool BoxFrustum(Bounds* _otherBound);
//
//	bool OboxSphere(Bounds* _otherBound);
//	bool OboxBox(Bounds* _otherBound);
//	bool OboxOBox(Bounds* _otherBound);
//	bool OboxFrustum(Bounds* _otherBound);
//
//	bool FrustumSphere(Bounds* _otherBound);
//	bool FrustumBox(Bounds* _otherBound);
//	bool FrustumOBox(Bounds* _otherBound);
//	bool FrustumFrustum(Bounds* _otherBound);
//};
//

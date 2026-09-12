#include "pch.h"
//#include "Bounds.h"
//
//#include "Transform.h"
//
//void Bounds::BuildSphere(float _radius)
//{
//	m_type = SPHERE;
//	m_sphere = new Sphere;
//	m_sphere->radius = _radius;
//	m_sphere->center = VEC3_ZERO;
//}
//void Bounds::BuildBox(Vector3f _extent)
//{
//	m_type = BOX;
//	m_box = new Box;
//	m_box->extent = _extent;
//	m_box->center = VEC3_ZERO;
//
//}
//void Bounds::BuildOBox(Vector3f _extent)
//{
//	m_type = OBOX;
//	m_oBox = new OBox;
//	m_oBox->extent = _extent;
//	m_oBox->center = VEC3_ZERO;
//	m_oBox->Quaternion = QUAT_IDENTITY;
//}
//void Bounds::BuildFrustum(Matrix _perspectiveFovLH)
//{
//	//from DirectXCollision
//	m_frustum = new Frustum;
//
//	static DirectX::XMVECTORF32 NDCPoints[6] =
//	{
//		{ { {  1.0f,  0.0f, 1.0f, 1.0f } } },   // right (at far plane)
//		{ { { -1.0f,  0.0f, 1.0f, 1.0f } } },   // left
//		{ { {  0.0f,  1.0f, 1.0f, 1.0f } } },   // top
//		{ { {  0.0f, -1.0f, 1.0f, 1.0f } } },   // bottom
//
//		{ { { 0.0f, 0.0f, 0.0f, 1.0f } } },     // near
//		{ { { 0.0f, 0.0f, 1.0f, 1.0f } } }      // far
//	};
//
//	XVector Determinant;
//	Matrix matInverse = DirectX::XMMatrixInverse(&Determinant, _perspectiveFovLH);
//
//	XVector Points[6];
//
//	for (size_t i = 0; i < 6; ++i)
//	{
//		// Transform point.
//		Points[i] = XMVector4Transform(NDCPoints[i], matInverse);
//	}
//
//	m_frustum->origin = Vector3f(0.0f, 0.0f, 0.0f);
//	m_frustum->orientation = Vector4f(0.0f, 0.0f, 0.0f, 1.0f);
//
//	Points[0] = DirectX::XMVectorMultiply(Points[0], DirectX::XMVectorReciprocal(DirectX::XMVectorSplatZ(Points[0])));
//	Points[1] = DirectX::XMVectorMultiply(Points[1], DirectX::XMVectorReciprocal(DirectX::XMVectorSplatZ(Points[1])));
//	Points[2] = DirectX::XMVectorMultiply(Points[2], DirectX::XMVectorReciprocal(DirectX::XMVectorSplatZ(Points[2])));
//	Points[3] = DirectX::XMVectorMultiply(Points[3], DirectX::XMVectorReciprocal(DirectX::XMVectorSplatZ(Points[3])));
//
//	m_frustum->near_ = DirectX::XMVectorGetZ(Points[4]);
//	m_frustum->far_ = DirectX::XMVectorGetZ(Points[5]);
//}
//
//void Bounds::UpdateBound(Transform* _transform)
//{
//	switch (m_type)
//	{
//	case Bounds::NONE:
//		break;
//	case Bounds::PLANE:
//		m_plane->center = _transform->position;
//		break;
//	case Bounds::SPHERE:
//		m_sphere->center = _transform->position;
//		break;
//	case Bounds::BOX:
//		m_box->center = _transform->position;
//		break;
//	case Bounds::OBOX:
//		m_oBox->center = _transform->position;
//		m_oBox->Quaternion = _transform->quaternion;
//		break;
//	case Bounds::FRUSTUM:
//		UpdateFrustum(_transform);
//		break;
//	default:
//		break;
//	}
//}
//bool Bounds::InterSect(Bounds* _otherBound)
//{
//
//}
//void Bounds::UpdateFrustum(Transform* _transform)
//{
//	//from DirectXCollision
//	XVector pos = DirectX::XMVectorSet(_transform->position.x, _transform->position.y, _transform->position.z, 1);
//	XVector foward = { _transform->forward.x,_transform->forward.y,_transform->forward.z,1.0f };
//	XVector target = DirectX::XMVectorAdd(pos, foward);
//	XVector up = DirectX::XMVectorSet(_transform->up.x, _transform->up.y, _transform->up.z, 1.0f);
//	Matrix view = DirectX::XMMatrixLookAtLH(pos, target, up);
//
//	DirectX::FXMMATRIX invView = DirectX::XMMatrixInverse(nullptr, view);
//
//	XVector vOrigin = DirectX::XMLoadFloat3(&m_frustum->origin);
//	XVector vOrientation = DirectX::XMLoadFloat4(&m_frustum->orientation);
//
//	Matrix nM;
//	nM.r[0] = DirectX::XMVector3Normalize(invView.r[0]);
//	nM.r[1] = DirectX::XMVector3Normalize(invView.r[1]);
//	nM.r[2] = DirectX::XMVector3Normalize(invView.r[2]);
//	nM.r[3] = DirectX::g_XMIdentityR3;
//
//	XVector Rotation = DirectX::XMQuaternionRotationMatrix(nM);
//	vOrientation = DirectX::XMQuaternionMultiply(vOrientation, Rotation);
//
//	vOrigin = XMVector3Transform(vOrigin, invView);
//
//	DirectX::XMStoreFloat3(&m_frustum->origin, vOrigin);
//	DirectX::XMStoreFloat4(&m_frustum->orientation, vOrientation);
//
//	XVector dX = DirectX::XMVector3Dot(invView.r[0],invView.r[0]);
//	XVector dY = DirectX::XMVector3Dot(invView.r[1],invView.r[1]);
//	XVector dZ = DirectX::XMVector3Dot(invView.r[2],invView.r[2]);
//
//	XVector d = DirectX::XMVectorMax(dX, DirectX::XMVectorMax(dY, dZ));
//	float Scale = sqrtf(DirectX::XMVectorGetX(d));
//
//	m_frustum->near_ *= Scale;
//	m_frustum->far_ *= Scale;
//}
//
//bool Bounds::SphereSphere(Bounds* _otherBound)
//{
//	return false;
//}
//bool Bounds::SphereBox(Bounds* _otherBound)
//{
//	return false;
//}
//bool Bounds::SphereOBox(Bounds* _otherBound)
//{
//	return false;
//}
//bool Bounds::SphereFrustum(Bounds* _otherBound)
//{
//	return false;
//}
//
//
//
//bool Bounds::BoxSphere(Bounds* _otherBound)
//{
//	return false;
//}
//bool Bounds::BoxBox(Bounds* _otherBound)
//{
//	return false;
//}
//bool Bounds::BoxOBox(Bounds* _otherBound)
//{
//	return false;
//}
//bool Bounds::BoxFrustum(Bounds* _otherBound)
//{
//	return false;
//}
//
//
//
//bool Bounds::OboxSphere(Bounds* _otherBound)
//{
//	return false;
//}
//bool Bounds::OboxBox(Bounds* _otherBound)
//{
//	return false;
//}
//bool Bounds::OboxOBox(Bounds* _otherBound)
//{
//	return false;
//}
//bool Bounds::OboxFrustum(Bounds* _otherBound)
//{
//	return false;
//}
//
//
//bool Bounds::FrustumSphere(Bounds* _otherBound)
//{
//	return false;
//}
//bool Bounds::FrustumBox(Bounds* _otherBound)
//{
//	return false;
//}
//bool Bounds::FrustumOBox(Bounds* _otherBound)
//{
//	return false;
//}
//bool Bounds::FrustumFrustum(Bounds* _otherBound)
//{
//	return false;
//}
//
//

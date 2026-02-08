#include "pch.h"
#include "Camera.h"

//Project includes
#include "MouseInput.h"
#include "MyUtils.h"
#include "Scene.h"

Camera::Camera(FPoint3 position, FVector3 direction, float aspectRatio, float fov, float nearPlane, float farPlane)
	: m_ONB{ MyUtils::MakeTransformation(position, direction) }
	, m_MoveSpeed{ .25f }
	, m_RotateSpeed{ .005f }
	, m_ScaleFactor{ ToRadians(fov / 2.f) }
	, m_AspectRatio{ aspectRatio }
	, m_NearPlane{ nearPlane }
	, m_FarPlane{ farPlane }
{
	CalcProjectionMatrices();
}

void Camera::HandleMouseInput(const MouseInput& input)
{
	if (input.IsLeftBtnDown())
	{
		if (input.IsRightBtnDown())
		{
			MoveUp(-input.deltaY * m_MoveSpeed);
		}
		else
		{
			RotateY(input.deltaX * m_RotateSpeed);
			MoveForward(-input.deltaY * m_MoveSpeed);
		}
	}
	else if (input.IsRightBtnDown())
	{
		RotateY(input.deltaX * m_RotateSpeed);
		RotateX(input.deltaY * m_RotateSpeed);
	}
}

const FMatrix4& Camera::GetONB() const
{
	return m_ONB;
}

FMatrix4 Camera::GetViewMatrix() const
{
	return Inverse(m_ONB);
}

void Camera::SetPosition(const FPoint3& position)
{
	m_ONB[3] = FVector4(position);
}

const FPoint3& Camera::GetPosition() const
{
	return reinterpret_cast<const FPoint3&>(m_ONB[3]);
}

void Camera::SetDirection(const FVector3& direction)
{
	MyUtils::RecalculateRotation(m_ONB, direction);
}

const FVector3& Camera::GetDirection() const
{
	return reinterpret_cast<const FVector3&>(m_ONB[2]);
}

void Camera::MoveUp(float amount)
{
	m_ONB[3][1] += amount;
}

void Camera::MoveForward(float amount)
{
	/*
		Multiplier is value that normalizes x & z of unitvector as if y was 0.
		By multiplying them to 1/cos, cos of the angle around x,
		and then multiply it with amount.
		This is faster than copy forwardvector, set y to 0, normalize, multiply by amount and add to position.
	*/
	const float multiplier{ amount / sqrtf(1.0f - m_ONB[2][1] * m_ONB[2][1]) };

	m_ONB[3][0] += m_ONB[2][0] * multiplier;
	m_ONB[3][2] += m_ONB[2][2] * multiplier;
}

void Camera::RotateX(float angle)
{
	m_ONB *= FMatrix4(MakeRotationX(angle));
}

void Camera::RotateY(float angle)
{
	const FVector4 position{ m_ONB[3] };
	m_ONB[3] = {};

	m_ONB = FMatrix4(MakeRotationY(angle)) * m_ONB;
	m_ONB[3] = position;
}

void Camera::SetMoveSpeed(float speed)
{
	m_MoveSpeed = -speed;
}

float Camera::GetMoveSpeed() const
{
	return -m_MoveSpeed;
}

void Camera::SetRotateSpeed(float speed)
{
	m_RotateSpeed = -speed;
}

float Camera::GetRotateSpeed() const
{
	return -m_RotateSpeed;
}

float Camera::GetFov() const
{
	return static_cast<float>(E_TO_DEGREES) * m_ScaleFactor * 2.f;
}

float Camera::GetScaleFactor() const
{
	return m_ScaleFactor;
}

float Camera::GetAspectRatio() const
{
	return m_AspectRatio;
}

float Camera::GetNearPlane() const
{
	return m_NearPlane;
}

float Camera::GetFarPlane() const
{
	return m_FarPlane;
}

const FMatrix4& Camera::GetProjectionMatrixLhs() const
{
	return m_ProjectionMatrixLhs;
}

const FMatrix4& Camera::GetProjectionMatrixRhs() const
{
	return m_ProjectionMatrixRhs;
}

void Camera::CalcProjectionMatrices()
{
	//left handed
	m_ProjectionMatrixLhs = 
	{
		FVector4{1.f / (m_AspectRatio * m_ScaleFactor), 0.f, 0.f, 0.f},
		FVector4{0.f, 1.f / m_ScaleFactor, 0.f,0.f},
		FVector4{0.f, 0.f, m_FarPlane / (m_FarPlane - m_NearPlane), 1.f},
		FVector4{0.f, 0.f, -(m_FarPlane * m_NearPlane) / (m_FarPlane - m_NearPlane), 0.f}
	};

	//right handed
	m_ProjectionMatrixRhs = m_ProjectionMatrixLhs;
	m_ProjectionMatrixRhs[2][2] = m_FarPlane / (m_NearPlane - m_FarPlane);
	m_ProjectionMatrixRhs[2][3] = -1.f;
	m_ProjectionMatrixRhs[3][2] = (m_FarPlane * m_NearPlane) / (m_NearPlane - m_FarPlane);
}
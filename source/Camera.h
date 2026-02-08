#pragma once

//Project includes
#include "EMath.h"

//Forward declarations
struct MouseInput;

//Using namespaces
using namespace Elite;

//used left hand coordinate system
class Camera
{
public:
	Camera(FPoint3 position, FVector3 direction, float aspectRatio = 1.f, float fov = 90.f, float nearPlane = .1f, float farPlane = 100.f);
	~Camera() = default;

	Camera(const Camera&) = delete;
	Camera(Camera&&) noexcept = delete;
	Camera& operator=(const Camera&) = delete;
	Camera& operator=(Camera&&) noexcept = delete;

	//-- Input --
	void HandleMouseInput(const MouseInput& input);

	//-- Location & Direction --
	void SetPosition(const FPoint3& position);
	void SetDirection(const FVector3& direction);
	const FMatrix4& GetONB() const;
	const FPoint3& GetPosition() const;
	const FVector3& GetDirection() const;
	FMatrix4 GetViewMatrix() const;

	//-- Movement --
	void MoveUp(float amount);
	void MoveForward(float amount);
	void RotateX(float angle);
	void RotateY(float angle);
	void SetMoveSpeed(float speed);
	void SetRotateSpeed(float speed);
	float GetMoveSpeed() const;
	float GetRotateSpeed() const;

	//-- View Settings --
	float GetFov() const;
	float GetScaleFactor() const;
	float GetAspectRatio() const;
	float GetNearPlane() const;
	float GetFarPlane() const;
	const FMatrix4& GetProjectionMatrixLhs() const;
	const FMatrix4& GetProjectionMatrixRhs() const;

private:
	FMatrix4 m_ONB;
	FMatrix4 m_ProjectionMatrixLhs;
	FMatrix4 m_ProjectionMatrixRhs;

	float m_MoveSpeed;
	float m_RotateSpeed;

	float m_ScaleFactor;
	float m_AspectRatio;
	float m_NearPlane;
	float m_FarPlane;

	void CalcProjectionMatrices();
};
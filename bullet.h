#pragma once

#include "gameObject.h"
#include "modelRenderer.h"

class Bullet : public GameObject
{
private:
	ID3D11InputLayout* m_VertexLayout;
	ID3D11VertexShader* m_VertexShader;
	ID3D11PixelShader* m_PixelShader;

	Vector3 m_Velocity{ 0.0f,0.0f,0.0f };// ë¨ìx
	float m_LifeTime{ 5.0f };// ê∂ë∂éûä‘

public:
	void Init() override;
	void Uninit() override;
	void Update() override;
	void Draw() override;

	void SetVelocity(const Vector3& Velocity) { m_Velocity = Velocity; }
};
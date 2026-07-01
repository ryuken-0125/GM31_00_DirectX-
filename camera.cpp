#include "main.h"
#include "manager.h"
#include "renderer.h"
#include "camera.h"
#include "player.h"
#include "keyboard.h"
#include "key_logger.h"

void Camera::Init()
{
	m_Layer = 0;
	m_Position = { 0.0f, 5.0f, -10.0f };
	m_Target = { 0.0f, 0.0f, 0.0f };
}

void Camera::Uninit()
{
}

void Camera::Update()
{
	Player* player = Manager::GetGameObject<Player>();
	Vector3 playerPos = player->GetPosition();

	float dt = 1.0f / 60.0f;

	//キー入力で回転
	if (!(KeyLogger_IsPressed(KK_RIGHT) && KeyLogger_IsPressed(KK_LEFT)))
	{
		if (KeyLogger_IsPressed(KK_LEFT))
		{
			m_Rotate.y += 5.0f * dt;
		}
		else if (KeyLogger_IsPressed(KK_RIGHT))
		{
			m_Rotate.y -= 5.0f * dt;
		}
	}

	// 線形補完
	float t = 0.1f;
	m_Target = m_Target * (1.0f - t) + 
			(playerPos + Vector3(0.0f,2.0f,0.0f)) * t;

	m_Position = m_Target + Vector3(sinf(m_Rotate.y) * 10.0f, 
									5.0f,
									-cosf(m_Rotate.y) * 10.0f);
}

void Camera::Draw()
{
	// プロジェクションマトリクス
	XMMATRIX projection = XMMatrixPerspectiveFovLH(1.0f,
		(float)SCREEN_WIDTH / SCREEN_HEIGHT, 1.0f, 1000.0f);

	Renderer::SetProjectionMatrix(projection);

	// ビューマトリクス
	XMFLOAT3 up = XMFLOAT3(0.0f, 1.0f, 0.0f);
	m_ViewMatrix = XMMatrixLookAtLH(XMLoadFloat3((XMFLOAT3*)&m_Position),
		XMLoadFloat3((XMFLOAT3*)&m_Target),
		XMLoadFloat3(&up));

	Renderer::SetViewMatrix(m_ViewMatrix);
}

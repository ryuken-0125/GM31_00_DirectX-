#include "main.h"
#include "manager.h"
#include "renderer.h"
#include "modelRenderer.h"
#include "player.h"
#include "keyboard.h"
#include "key_logger.h"
#include "camera.h"
#include "bullet.h"

void Player::Init()
{
	m_Layer = 1;
	m_Position = { 0.0f, 0.0f, 0.0f };

	ModelRenderer* modelRenderer = AddComponent<ModelRenderer>(this);
	modelRenderer->Load("asset\\model\\player.obj");

	// シェーダー読み込み
	Renderer::CreateVertexShader(&m_VertexShader, &m_VertexLayout, "shader\\unlitTextureVS.cso");
	Renderer::CreatePixelShader(&m_PixelShader, "shader\\unlitTexturePS.cso");
}

void Player::Uninit()
{
	m_VertexLayout->Release();
	m_VertexShader->Release();
	m_PixelShader->Release();

	GameObject::Uninit();
}

void Player::Update()
{
	float dt = 1.0f / 60.0f;
	float speed = 50.0f;

	Camera* camera = Manager::GetGameObject<Camera>();
	Vector3 forward = camera->GetForward();
	Vector3 right = camera->GetRight();

	forward.y = 0.0f;
	forward.Normalize();

	right.y = 0.0f;
	right.Normalize();

	// キー入力による加速
	if (!(KeyLogger_IsPressed(KK_W) && KeyLogger_IsPressed(KK_S)))
	{
		if (KeyLogger_IsPressed(KK_W))
		{
			m_Velocity += forward * speed * dt;
		}
		else if (KeyLogger_IsPressed(KK_S))
		{
			m_Velocity -= forward * speed * dt;
		}
	}
	if (!(KeyLogger_IsPressed(KK_A) && KeyLogger_IsPressed(KK_D)))
	{
		if (KeyLogger_IsPressed(KK_D))
		{
			m_Velocity += right * speed * dt;
		}
		else if (KeyLogger_IsPressed(KK_A))
		{
			m_Velocity -= right * speed * dt;
		}
	}

	// 移動方向に回転
	m_Rotate.y = atan2f(m_Velocity.x, m_Velocity.z);

	// ジャンプ
	if (KeyLogger_IsTrigger(KK_SPACE))
	{
		m_Velocity.y += 20.0f;// 撃力(瞬間的な力)
	}

	// 重力
	m_Velocity.y += -50.0f * dt;

	// 抵抗力
	m_Velocity.x += -m_Velocity.x * 5.0f * dt;
	m_Velocity.z += -m_Velocity.z * 5.0f * dt;

	// 位置更新
	m_Position += m_Velocity * dt;

	// 地面衝突判定
	if (m_Position.y < 0.0f)
	{
		m_Position.y = 0.0f;
		m_Velocity.y = 0.0f;
	}

	// 弾の発射
	if (KeyLogger_IsPressed(KK_UP))
	{
		Bullet* bullet = Manager::AddGameObject<Bullet>();
		bullet->SetPosition(m_Position);
		bullet->SetVelocity(GetForward() * 30.0f);
	}


	GameObject::Update();
}

void Player::Draw()
{
	// 入力レイアウト設定
	Renderer::GetDeviceContext()->IASetInputLayout(m_VertexLayout);

	// シェーダ設定
	Renderer::GetDeviceContext()->VSSetShader(m_VertexShader, NULL, 0);
	Renderer::GetDeviceContext()->PSSetShader(m_PixelShader, NULL, 0);

	// マトリクス設定
	XMMATRIX world, scale, rot, trans;
	scale = XMMatrixScaling(m_Scale.x, m_Scale.y, m_Scale.z);// 拡大縮小
	rot = XMMatrixRotationRollPitchYaw(m_Rotate.x, m_Rotate.y + XM_PI, m_Rotate.z);// 回転
	trans = XMMatrixTranslation(m_Position.x, m_Position.y, m_Position.z);// 平行移動
	world = scale * rot * trans;

	Renderer::SetWorldMatrix(world);

	GameObject::Draw();// 継承元のDraw()を呼び出す
}
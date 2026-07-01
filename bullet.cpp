#include "main.h"
#include "manager.h"
#include "renderer.h"
#include "modelRenderer.h"
#include "bullet.h"
#include "keyboard.h"
#include "enemy.h"
#include "explosion.h"

void Bullet::Init()
{
	m_Layer = 1;
	m_Position = { 0.0f, 0.0f, 0.0f };

	ModelRenderer* modelRenderer = AddComponent<ModelRenderer>(this);
	modelRenderer->Load("asset\\model\\bullet.obj");

	// シェーダー読み込み
	Renderer::CreateVertexShader(&m_VertexShader, &m_VertexLayout, "shader\\unlitTextureVS.cso");
	Renderer::CreatePixelShader(&m_PixelShader, "shader\\unlitTexturePS.cso");
}

void Bullet::Uninit()
{
	m_VertexLayout->Release();
	m_VertexShader->Release();
	m_PixelShader->Release();

	GameObject::Uninit();
}

void Bullet::Update()
{
	float dt = 1.0f / 60.0f;

	m_Position += m_Velocity * dt;

	// 敵との衝突判定
	auto enemies = Manager::GetGameObjects<Enemy>();
	for(auto enemy : enemies)
	{
		Vector3 direction = enemy->GetPosition() - m_Position;
		float length = direction.length();

		if(length < 1.0f)// 衝突判定
		{
			enemy->SetDestroy();// 敵を削除する予約
			SetDestroy();// 自分自身を削除する予約

			// 爆発エフェクト生成
			Manager::AddGameObject<Explosion>()->SetPosition(enemy->GetPosition());

			break;
		}
	}

	m_LifeTime -= dt;
	if (m_LifeTime <= 0.0f)
	{
		// 自分自身を削除する予約
		SetDestroy();
	}

	GameObject::Update();
}

void Bullet::Draw()
{
	// 入力レイアウト設定
	Renderer::GetDeviceContext()->IASetInputLayout(m_VertexLayout);

	// シェーダ設定
	Renderer::GetDeviceContext()->VSSetShader(m_VertexShader, NULL, 0);
	Renderer::GetDeviceContext()->PSSetShader(m_PixelShader, NULL, 0);

	// マトリクス設定
	XMMATRIX world, scale, rot, trans;
	scale = XMMatrixScaling(m_Scale.x, m_Scale.y, m_Scale.z);				// 拡大縮小
	rot = XMMatrixRotationRollPitchYaw(m_Rotate.x, m_Rotate.y, m_Rotate.z);	// 回転
	trans = XMMatrixTranslation(m_Position.x, m_Position.y, m_Position.z);	// 平行移動
	world = scale * rot * trans;

	Renderer::SetWorldMatrix(world);

	GameObject::Draw();// 継承元のDraw()を呼び出す
}
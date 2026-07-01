#include "main.h"
#include "manager.h"
#include "renderer.h"
#include "polygon2D.h"
#include "camera.h"
#include "field.h"
#include "player.h"
#include "enemy.h"
#include "bullet.h"
#include "tree.h"
#include "explosion.h"
#include "sky.h"
#include "Scene.h"

std::list<GameObject*>Manager::m_GameObjects;// staticメンバ変数はCPPファイルで定義する必要がある

/*
void Manager::Init()
{
	Renderer::Init();

	GameObject* gameObject;

	AddGameObject<Camera>();
	AddGameObject<Sky>();
	AddGameObject<Field>();
	AddGameObject<Player>();

	AddGameObject<Enemy>()->SetPosition({ -2.0f,0.0f,1.0f });
	AddGameObject<Enemy>()->SetPosition({  0.0f,0.0f,1.0f });
	AddGameObject<Enemy>()->SetPosition({  2.0f,0.0f,1.0f });

	for (int i = 0; i < 20; i++)
	{
		Vector3 position = { (float)(rand() % 40 - 20),0.0f,(float)(rand() % 40 - 10) };
		AddGameObject<Tree>()->SetPosition(position);
	}

	AddGameObject<Polygon2D>();
}
*/

void Manager::Init()
{
	Renderer::Init();

	SceneManager::Init(SceneType::TITLE);
}



void Manager::Uninit()
{
	for (GameObject* gameObject : m_GameObjects)
	{
		gameObject->Uninit();
		delete gameObject;
	}

	Renderer::Uninit();
}

/*
void Manager::Update()
{
	for (GameObject* gameObject : m_GameObjects)
	{
		gameObject->Update();
	}

	// ゲームオブジェクト削除 ラムダ式
	m_GameObjects.remove_if([](GameObject* object)
	{
		return object->Destroy();
	});
}
*/

void Manager::Update()
{
	// シーンの更新（シーン切り替えやタイマーの進行を行う）
	SceneManager::Update();

	// 既存のオブジェクト更新処理
	for (GameObject* gameObject : m_GameObjects)
	{
		gameObject->Update();
	}
	m_GameObjects.remove_if([](GameObject* object) {
		return object->Destroy();
		});
}

void Manager::Draw()
{
	Renderer::Begin();

	for (int layer = 0; layer < 4; layer++)
	{
		for (GameObject* gameObject : m_GameObjects)
		{
			if(gameObject->GetLayer() == layer)
			gameObject->Draw();
		}
	}

	Renderer::End();
}


void Manager::Clear()
{
	for (GameObject* gameObject : m_GameObjects)
	{
		gameObject->Uninit();
		delete gameObject;
	}
	m_GameObjects.clear();
}
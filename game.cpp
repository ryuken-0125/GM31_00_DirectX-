#include "game.h"
#include "manager.h"
#include "camera.h"
#include "sky.h"
#include "field.h"
#include "player.h"
#include "enemy.h"
#include "tree.h"
#include "polygon2D.h"
#include <cstdlib>

GameScene::GameScene() : m_IsEnemyAllClear(false), m_ClearTimer(0)
{
}

GameScene::~GameScene()
{
}

void GameScene::Init()
{
    m_IsEnemyAllClear = false;
    m_ClearTimer = 0;

    Manager::AddGameObject<Camera>();
    Manager::AddGameObject<Sky>();
    Manager::AddGameObject<Field>();
    Manager::AddGameObject<Player>();

    Manager::AddGameObject<Enemy>()->SetPosition({ -2.0f, 0.0f, 1.0f });
    Manager::AddGameObject<Enemy>()->SetPosition({ 0.0f, 0.0f, 1.0f });
    Manager::AddGameObject<Enemy>()->SetPosition({ 2.0f, 0.0f, 1.0f });

    for (int i = 0; i < 20; i++)
    {
        Vector3 position = { (float)(rand() % 40 - 20), 0.0f, (float)(rand() % 40 - 10) };
        Manager::AddGameObject<Tree>()->SetPosition(position);
    }
}

void GameScene::Uninit()
{
}

void GameScene::Update()
{
    // 敵がまだ全滅していない場合、生存チェックを行う
    if (!m_IsEnemyAllClear)
    {
        // ManagerからEnemyを取得し、一つも存在しなければ全滅と判定
        Enemy* enemy = Manager::GetGameObject<Enemy>();
        if (enemy == nullptr)
        {
            m_IsEnemyAllClear = true;
        }
    }
    else
    {
        m_ClearTimer++;
        // 敵を全部倒した5秒後（300フレーム）にリザルトへ遷移
        if (m_ClearTimer >= 300)
        {
            SceneManager::ChangeScene(SceneType::RESULT);
        }
    }
}

void GameScene::Draw()
{
}
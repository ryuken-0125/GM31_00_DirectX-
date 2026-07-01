#include "Scene.h"
#include "title.h"
#include "game.h"
#include "result.h"
#include "manager.h"

Scene* SceneManager::m_CurrentScene = nullptr;
SceneType SceneManager::m_NextSceneType = SceneType::NONE;

void SceneManager::Init(SceneType startScene)
{
    m_NextSceneType = SceneType::NONE;
    ChangeScene(startScene);
}

void SceneManager::Uninit()
{
    if (m_CurrentScene)
    {
        m_CurrentScene->Uninit();
        delete m_CurrentScene;
        m_CurrentScene = nullptr;
    }
}

void SceneManager::Update()
{
    // シーン切り替え要求がある場合の処理
    if (m_NextSceneType != SceneType::NONE)
    {
        if (m_CurrentScene)
        {
            m_CurrentScene->Uninit();
            delete m_CurrentScene;
            m_CurrentScene = nullptr;
        }

        // シーン切り替え時に既存のマネージャー内のゲームオブジェクトをすべてクリアする
        Manager::Clear();

        switch (m_NextSceneType)
        {
        case SceneType::TITLE:
            m_CurrentScene = new TitleScene();
            break;
        case SceneType::GAME:
            m_CurrentScene = new GameScene();
            break;
        case SceneType::RESULT:
            m_CurrentScene = new ResultScene();
            break;
        default:
            break;
        }

        if (m_CurrentScene)
        {
            m_CurrentScene->Init();
        }
        m_NextSceneType = SceneType::NONE;
    }

    // 現在のシーンの更新処理
    if (m_CurrentScene)
    {
        m_CurrentScene->Update();
    }
}

void SceneManager::Draw()
{
    // 現在のシーン固有の描画処理があれば実行
    if (m_CurrentScene)
    {
        m_CurrentScene->Draw();
    }
}

void SceneManager::ChangeScene(SceneType nextSceneType)
{
    m_NextSceneType = nextSceneType;
}
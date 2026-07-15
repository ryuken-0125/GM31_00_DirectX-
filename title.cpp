#include "title.h"
#include "manager.h"
#include "polygon2D.h"

TitleScene::TitleScene() : m_Timer(0)
{
}

TitleScene::~TitleScene()
{
}

void TitleScene::Init()
{
    m_Timer = 0;

    // タイトル画面の画像表示用オブジェクトを配置
    Manager::AddGameObject<Polygon2D>();
}

void TitleScene::Uninit()
{
}

void TitleScene::Update()
{
    m_Timer++;

    // 60FPS想定：3秒（180フレーム）経過したらゲーム画面に自動遷移
    if (m_Timer >= 180)
    {
        SceneManager::ChangeScene(SceneType::GAME);
    }
}

void TitleScene::Draw()
{

}
#include "result.h"
#include "manager.h"
#include "polygon2D.h"
#include "keyboard.h"

ResultScene::ResultScene() : m_Timer(0)
{
}

ResultScene::~ResultScene()
{
}

void ResultScene::Init()
{
    m_Timer = 0;

    // リザルト画面の画像表示用オブジェクトを配置
    Manager::AddGameObject<Polygon2D>();
}

void ResultScene::Uninit()
{
}

void ResultScene::Update()
{
    m_Timer++;

    // 3秒（180フレーム）でタイトルに戻る
    if (m_Timer >= 180 || Keyboard_IsKeyDownTrigger(KK_ENTER))
    {
        SceneManager::ChangeScene(SceneType::TITLE);
    }
}

void ResultScene::Draw()
{
}
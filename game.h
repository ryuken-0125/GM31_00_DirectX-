#pragma once
#include "Scene.h"

class GameScene : public Scene
{
private:
    bool m_IsEnemyAllClear; // 敵全滅フラグ
    int m_ClearTimer;       // 全滅後の遷移用タイマー

public:
    GameScene();
    virtual ~GameScene() override;
    virtual void Init() override;
    virtual void Uninit() override;
    virtual void Update() override;
    virtual void Draw() override;
};
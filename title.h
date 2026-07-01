#pragma once
#include "Scene.h"

class TitleScene : public Scene
{
private:
    int m_Timer; // 遷移用タイマー

public:
    TitleScene();
    virtual ~TitleScene() override;
    virtual void Init() override;
    virtual void Uninit() override;
    virtual void Update() override;
    virtual void Draw() override;
};
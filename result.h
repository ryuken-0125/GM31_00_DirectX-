#pragma once
#include "Scene.h"

class ResultScene : public Scene
{
private:
    int m_Timer;

public:
    ResultScene();
    virtual ~ResultScene() override;
    virtual void Init() override;
    virtual void Uninit() override;
    virtual void Update() override;
    virtual void Draw() override;
};
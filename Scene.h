#pragma once

enum class SceneType
{
    NONE,
    TITLE,
    GAME,
    RESULT
};

// すべてのシーンの基底となるクラス
class Scene
{
public:
    virtual ~Scene() {}
    virtual void Init() = 0;
    virtual void Uninit() = 0;
    virtual void Update() = 0;
    virtual void Draw() = 0;
};

// シーンの切り替えと実行を完全に制御する管理クラス
class SceneManager
{
private:
    static Scene* m_CurrentScene;
    static SceneType m_NextSceneType;

public:
    static void Init(SceneType startScene);
    static void Uninit();
    static void Update();
    static void Draw();
    static void ChangeScene(SceneType nextSceneType);
};
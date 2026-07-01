#pragma once
#include "main.h"
#include "component.h"

class GameObject
{
protected:// 外部からアクセスできない、継承先からアクセスできる
	bool m_Destroy = false;

	int m_Layer = 1;// 描画順番レイヤー番号

	Vector3 m_Position{ 0.0f,0.0f,0.0f };
	Vector3 m_Rotate{ 0.0f,0.0f,0.0f };
	Vector3 m_Scale{ 1.0f,1.0f,1.0f };

	std::list<Component*>m_Components;

public:
	int GetLayer() { return m_Layer; }

	void SetPosition(const Vector3& Position) { m_Position = Position; }
	void SetRotate(const Vector3& Rotate) { m_Rotate = Rotate; }
	void SetScale(const Vector3& Scale) { m_Scale = Scale; }

	Vector3 GetPosition(){ return m_Position; }

	void SetDestroy(){ m_Destroy = true; }

	bool Destroy()
	{
		if(m_Destroy)
		{
			Uninit();
			delete this;
			return true;
		}
		else
		{
			return false;
		}
	}


	virtual void Init() {}// 仮想関数
	virtual void Uninit() 
	{
		for (Component* component : m_Components)// 範囲for文
		{
			component->Uninit();// ポリモーフィズム、多態性
			delete component;
		}
	}

	virtual void Update() 
	{
		for (Component* component : m_Components)
		{
			component->Update();
		}
	}

	virtual void Draw() 
	{
		for (Component* component : m_Components)
		{
			component->Draw();
		}
	}

	template<typename T>// テンプレート関数
	T* AddComponent(GameObject* Object)
	{
		T* component = new T(Object);
		component->Init();
		m_Components.push_back(component);

		return component;
	}

	virtual Vector3 GetForward()
	{
		XMMATRIX rot = XMMatrixRotationRollPitchYaw(m_Rotate.x, m_Rotate.y, m_Rotate.z);

		Vector3 forward;
		XMStoreFloat3((XMFLOAT3*)&forward, rot.r[2]);
		return forward;
	}

	virtual Vector3 GetRight()
	{
		XMMATRIX rot = XMMatrixRotationRollPitchYaw(m_Rotate.x, m_Rotate.y, m_Rotate.z);

		Vector3 forward;
		XMStoreFloat3((XMFLOAT3*)&forward, rot.r[0]);
		return forward;
	}

	virtual Vector3 GetUp()
	{
		XMMATRIX rot = XMMatrixRotationRollPitchYaw(m_Rotate.x, m_Rotate.y, m_Rotate.z);

		Vector3 forward;
		XMStoreFloat3((XMFLOAT3*)&forward, rot.r[1]);
		return forward;
	}
};

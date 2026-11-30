#pragma once
#include "Base/Base.h"
class KeyItem :public Base {
public:
	CImage m_img;

public:
	KeyItem(const CVector2D& pos);
	void Update()override;
	void Draw()override;
};
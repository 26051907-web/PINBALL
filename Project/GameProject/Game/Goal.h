#pragma once
#include "Base/Base.h"
class Goal :public Base {
public:
	CImage m_img;

public:
	Goal(const CVector2D& pos);
	void Update()override;
	void Draw()override;
};
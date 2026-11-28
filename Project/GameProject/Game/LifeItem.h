#pragma once
#include "Base/Base.h"
class LifeItem :public Base {
public:
	CImage m_imgName;

public:
	LifeItem(const CVector2D& pos, const std::string& imgName);
	void Update()override;
	void Draw()override;
};
#pragma once
#include "Base/Base.h"
class LifeItem :public Base {
public:
	CImage m_imgName;
	CVector2D m_startPos;//ƒAƒCƒeƒ€‚ªÅ‰‚É‚ ‚Á‚½êŠ
	float m_floatTime = 0.0f;//‚Ó‚æ‚Ó‚æŠÔ‚ğŠÇ—‚·‚é•Ï”
public:
	LifeItem(const CVector2D& pos, const std::string& imgName);
	void Update()override;
	void Draw()override;
};
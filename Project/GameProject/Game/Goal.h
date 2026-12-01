#pragma once
#include "Base/Base.h"
class Goal :public Base {
public:
	CImage m_img;
	bool m_isTriggered = false;//‚±‚ÌƒS[ƒ‹‚ª‚·‚Å‚É”­“®‚µ‚½‚©

public:
	Goal(const CVector2D& pos);
	void Update()override;
	void Draw()override;
};
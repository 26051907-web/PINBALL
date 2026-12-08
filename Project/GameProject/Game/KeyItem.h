#pragma once
#include "Base/Base.h"
class KeyItem :public Base {
public:
	CImage m_img;

public:
	enum
	{
		eAnimKey,
	};
	KeyItem(const CVector2D& pos);
	void Update()override;
	void Draw()override;

	static TexAnimData _anim_data[];
};
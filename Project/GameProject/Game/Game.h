#pragma once
#include "Base/Base.h"

class Game :public Base
{
private:
	//残機
	int m_lives;
	//今、復活待ちか
	bool m_isRespawning;

	CImage m_lifeImg;   // 通常の残機 表示用
	CImage m_lostImg;   // 失った残機 表示用
public:
	Game();
	void Update()override;
	void Draw()override;
	void RecoverLife();
};
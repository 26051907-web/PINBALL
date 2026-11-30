#pragma once
#include "Base/Base.h"

class Game :public Base
{
private:
	int m_lives;//残機
	bool m_isRespawning;//今、復活待ちか
	bool m_hasKey = false;//鍵を所持しているか

	CImage m_lifeImg;   // 通常の残機 表示用
	CImage m_lostImg;   // 失った残機 表示用
public:
	Game();
	void Update()override;
	void Draw()override;
	void RecoverLife();
	void AcquireKey();//鍵を取得したことをGameに伝える
	bool HasKey() const;//鍵所持状態を返す
};
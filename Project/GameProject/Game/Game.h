#pragma once
#include "Base/Base.h"

class Game :public Base
{
private:
	int m_lives;//残機
	bool m_isRespawning;//今、復活待ちか
	bool m_hasKey = false;//鍵を所持しているか
	bool m_isStageTransitionRequested = false;//ステージ移動の予約があるか

	CImage m_lifeImg;   // 通常の残機 表示用
	CImage m_lostImg;   // 失った残機 表示用

	//int m_stage = 1;
	int m_stage = 2;
public:
	Game(int stage);
	void Update()override;
	void Draw()override;
	int GetStage() const;
	void RecoverLife();
	void AcquireKey();//鍵を取得したことをGameに伝える
	bool HasKey() const;//鍵所持状態を返す
	void RequestStageTransition();//ステージ変更予約
	void ProcessStageTransition();//ステージ切り替え
};
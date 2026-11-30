#pragma once
#include "Base/Base.h"

class Result :public Base
{
private:
	int m_cnt;
	bool m_isClear;

public:
	Result(bool isClear);
	void Update()override;
	void Draw()override;

};
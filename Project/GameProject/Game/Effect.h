#pragma once
#include "Base/Base.h"

class Effect : public Base
{
public:
    Effect(const CVector2D& pos);
    void Update() override;
    void Draw() override;

private:
    CImage m_img;
    float m_timer = 0.0f;//エフェクトが表示されている時間を数える
};
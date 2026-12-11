#pragma once
#include "Base/Base.h"

enum EffectType
{
    eEffect_Life,
    eEffect_Key
};
class Effect : public Base
{
public:
    Effect(const CVector2D& pos, EffectType type);
    void Update() override;
    void Draw() override;
private:
    CImage m_img;
    float m_timer = 0.0f;//エフェクトが表示されている時間を数える
    float m_lifeTime = 0.0f;
};
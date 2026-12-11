#include "Effect.h"

static TexAnim _Effect[] = {
    {0, 4},
    {1, 4},
    {2, 4},
    {3, 4},
    {4, 4},
    {5, 4},
    {6, 4},
    {7, 4},
    {8, 4},
    {9, 4},
    {10, 4},
    {11, 4},
    {12, 4},
    {13, 4},
};

TexAnimData EffectAnimData[] = {
    ANIMDATA(_Effect),
};

static TexAnim _KeyEffect[] = {
    {0, 4},
    {1, 4},
    {2, 4},
    {3, 4},
    {4, 4},
};

TexAnimData KeyEffectAnimData[] = {
    ANIMDATA(_KeyEffect),
};

Effect::Effect(const CVector2D& pos, EffectType type)
    : Base(eType_Effect)
{
    m_pos = pos;

    if (type == eEffect_Life)
    {
        m_lifeTime = 56.0f / 60.0f;

        m_img = COPY_RESOURCE("Effect", CImage);
        m_img.Load("Image/smoke_Anim.png", EffectAnimData, 80, 80);
    }
    else if (type == eEffect_Key)
    {
        m_lifeTime = 20.0f / 60.0f;

        m_img = COPY_RESOURCE("KeyEffect", CImage);
        m_img.Load("Image/star_Anim.png", KeyEffectAnimData, 80, 80);
    }
    
    m_img.SetCenter(40, 40);
    m_img.SetSize(80, 80);
    m_img.ChangeAnimation(0, false);
}
void Effect::Update()
{
    m_img.UpdateAnimation();

    m_timer += 1.0f / 60.0f;

    if (m_timer >= m_lifeTime)//ÇªÇÍÇºÇÍÇ…ê›íËÇµÇΩéıñΩÇ≈è¡Ç¶ÇÈ
    {
        SetKill();
    }
}
void Effect::Draw()
{
    m_img.SetPos(m_pos);
    m_img.Draw();
}
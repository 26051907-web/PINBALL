#include "Base/Base.h"
#include "Game/LifeItem.h"
#include "Game/Game.h"
#include <cmath>
#include "Game/Effect.h"

LifeItem::LifeItem(const CVector2D& pos, const std::string& imgName)
    :Base(eType_LifeItem)
{
    m_imgName = COPY_RESOURCE(imgName, CImage);
    m_pos = pos;
    m_startPos = pos;
    //浮遊タイミングをずらす
    m_floatTime = (float)(rand() % 628) / 100.0f;//アイテムごとに開始時間ランダム 
                                                 //% 628：0?627の範囲にする　/ 100.0f：0.00?6.27くらいの時間にする
    m_rad = 29;
    m_imgName.SetCenter(29, 29);
    m_imgName.SetSize(58, 58);

}
void LifeItem::Update()
{
    m_floatTime += 0.05f;//0.05f：揺れの速さ
    m_pos.y = m_startPos.y + std::sin(m_floatTime) * 5.0f;//5.0f：上下に動く幅  sin()：滑らかな往復運動

    //プレイヤーを1体探して、そのポインタを player に保存する
    Base* player = Base::FindObject(eType_Player);
    //プレイヤーが存在して、自身(アイテム）と接触している
    if (player != nullptr && CollisionCircle(player, this))
    {
        //Gameオブジェクトを探して、そのポインタを game に保存する
        Base* gameScene = Base::FindObject(eType_Scene);
        //Base型のポインタをdynamic_castでGame型に変換　使いたいRecoverLife()がGame型
        Game* game = dynamic_cast<Game*>(gameScene);

        if (game != nullptr)
        {
            game->RecoverLife();
            SetKill();
            new Effect(m_pos, eEffect_Life);
        }
    }
}
void LifeItem::Draw()
{
    m_imgName.SetPos(m_pos);
    m_imgName.Draw();
}
#include "Base/Base.h"
#include "Game/KeyItem.h"
#include "Game/Game.h"
#include "Game/Effect.h"

static TexAnim _Key[] = {

    {0,7},
    {1,7},
    {2,7},
    {3,7},
    {4,7},
    {5,7},
};

TexAnimData AnimData[] = {
    ANIMDATA(_Key),
};
KeyItem::KeyItem(const CVector2D& pos)
    :Base(eType_KeyItem)
{
    m_img = COPY_RESOURCE("KeyItem", CImage);
    m_pos = pos;
    m_rad = 40;
    m_img.SetCenter(40, 40);
    m_img.SetSize(80, 80);

    m_img.Load("Image/Key_Anim.png", AnimData, 80, 80);
    m_img.ChangeAnimation(0, true);
}
void KeyItem::Update()
{
    m_img.UpdateAnimation();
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
            game->AcquireKey();
            SetKill();
            new Effect(m_pos, eEffect_Key);
        }
    }
}
void KeyItem::Draw()
{
    m_img.SetPos(m_pos);
    m_img.SetSize(80, 80);
    m_img.Draw();
}
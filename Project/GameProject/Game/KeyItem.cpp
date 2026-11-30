#include "Base/Base.h"
#include "Game/KeyItem.h"
#include "Game/Game.h"

KeyItem::KeyItem(const CVector2D& pos)
    :Base(eType_KeyItem)
{
    m_img = COPY_RESOURCE("KeyItem", CImage);
    m_pos = pos;
    m_rad = 16;
    m_img.SetCenter(16, 16);
    //m_img.SetSize(32, 32);

}
void KeyItem::Update()
{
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
        }
    }
}
void KeyItem::Draw()
{
    m_img.SetPos(m_pos);
    m_img.Draw();
}
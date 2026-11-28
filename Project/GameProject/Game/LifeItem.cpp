#include "Base/Base.h"
#include "Game/LifeItem.h"
#include "Game/Game.h"

LifeItem::LifeItem(const CVector2D& pos, const std::string& imgName)
    :Base(eType_LifeItem)
{
    m_imgName = COPY_RESOURCE(imgName, CImage);
    m_pos = pos;
    m_rad = 24;
    m_imgName.SetCenter(24, 24);
    m_imgName.SetSize(48, 48);

}
void LifeItem::Update()
{
    //プレイヤーを1体探して、そのポインタを player に保存する
    Base* player = Base::FindObject(eType_Player);
    //プレイヤーが存在して、自身(アイテム）と接触している
    if (player != nullptr && CollisionCircle(player, this))
    {
        //Gameオブジェクトを探して、そのポインタを game に保存する
        Base* gameScene = Base::FindObject(eType_Scene);
        //Base型のポインタをdynamic_castでGame型に変換　使いたいRecoverLife()がGame型
        Game* game = dynamic_cast<Game*>(gameScene);//pに聞けえええ

        if (game != nullptr)
        {
            game->RecoverLife();
            SetKill();
        }
    }
}
void LifeItem::Draw()
{
    m_imgName.SetPos(m_pos);
    m_imgName.Draw();
}
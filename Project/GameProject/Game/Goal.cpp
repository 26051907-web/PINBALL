#include "Base/Base.h"
#include "Game/Goal.h"
#include "Game/Game.h"
#include "Title/Result.h"

Goal::Goal(const CVector2D& pos)
    :Base(eType_Goal)
{
    m_img = COPY_RESOURCE("Goal", CImage);
    m_pos = pos;
    m_rad = 16;
    m_img.SetCenter(16, 16);
    //m_img.SetSize(32, 32);

}
void Goal::Update()
{
    if (m_isTriggered)
    {
        return;
    }

    //OutputDebugString("Goal Update\n");

    Base* player = Base::FindObject(eType_Player);
    if (player != nullptr && CollisionCircle(player, this))
    {
        //Gameオブジェクトを探して、そのポインタを game に保存する
        Base* gameScene = Base::FindObject(eType_Scene);
        //Base型のポインタをdynamic_castでGame型に変換　使いたいHasKey()がGame型
        Game* game = dynamic_cast<Game*>(gameScene);

        if (game != nullptr && game->HasKey())
        {
            m_isTriggered = true;//このゴールがすでに発動したか
            game->RequestStageTransition();
        }
    }
}
void Goal::Draw()
{
    m_img.SetPos(m_pos);
    m_img.Draw();
}
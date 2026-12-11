#include "Game/Game.h"
#include "Game/Player.h"
#include "Game/Wall.h"
#include "Game/Flipper.h"
#include "Title/Result.h"
#include "Game/SlopeWall.h"
#include "Game/Bumper.h"
#include "Game/LifeItem.h"
#include "Game/Goal.h"
#include "Game/KeyItem.h"

Game::Game(int stage) :Base(eType_Scene)
{
    //Gameが残機3を覚えておける
    m_lives = 3;
    //復活待ちか
    m_isRespawning = false;
    m_stage = stage;

    OutputDebugString("Game constructor stage: ");
    OutputDebugString(std::to_string(m_stage).c_str());
    OutputDebugString("\n");
    
    m_lifeImg = COPY_RESOURCE("Life", CImage);
    m_lostImg = COPY_RESOURCE("!Life", CImage);
    m_lifeImg.SetSize(32, 32);
    m_lostImg.SetSize(32, 32);
    m_lifeImg.SetCenter(16, 16);
    m_lostImg.SetCenter(16, 16);

    if (m_stage == 1)
    {
        new Player(CVector2D(960, 400));

        new Wall(CVector2D(225, 620));
        new Wall(CVector2D(1695, 620));

        new Wall(CVector2D(960, -750));
        new Wall(CVector2D(675, -750));
        new Wall(CVector2D(1245, -750));

        //小型壁
        //new Wall(CVector2D(1295, 550), 30, 290);
        new Wall(CVector2D(1395, 953), 30, 290);

        new SlopeWall(CVector2D(400, 0), true, 300);
        new SlopeWall(CVector2D(1520, 0), false, 300);

        //new SlopeWall(CVector2D(400, 750), true, 450);//隙間なし
        //new SlopeWall(CVector2D(527, 822), true, 305);//完全左右対称
        new SlopeWall(CVector2D(499, 808), true, 335);
        new SlopeWall(CVector2D(1393, 823), false, 305);

        new SlopeWall(CVector2D(400, 905), true, 380);
        new SlopeWall(CVector2D(1393, 970), false, 300);

        //中央
        new Flipper(CVector2D(800, 970), true);
        new Flipper(CVector2D(1120, 970), false);

        //壁隣接組
        new Bumper(CVector2D(500, 450));
        new Bumper(CVector2D(1420, 450), true);//左向き

        new Bumper(CVector2D(760, 170));
        new Bumper(CVector2D(1160, 170), true);//左向き

        new Bumper(CVector2D(720, 380));
        new Bumper(CVector2D(1200, 380), true);//左向き

        new Bumper(CVector2D(780, 600));
        new Bumper(CVector2D(1140, 600), true);//左向き

        new LifeItem(CVector2D(960, 590), "Purinn");
        new LifeItem(CVector2D(960, 450), "Pancake");
        new LifeItem(CVector2D(1250, 275), "Egg");
        new LifeItem(CVector2D(670, 275), "Takoyaki");

        new KeyItem(CVector2D(500, 370));
        new Goal(CVector2D(960, 202));
    }
    else if (m_stage == 2)
    {
        new Player(CVector2D(960, 400));

        new Wall(CVector2D(225, 620));
        new Wall(CVector2D(1695, 620));

        new Wall(CVector2D(960, -750));
        new Wall(CVector2D(675, -750));
        new Wall(CVector2D(1245, -750));

        //チャッピー提案
        new SlopeWall(CVector2D(440, 250), true, 260);
        new SlopeWall(CVector2D(820, 400), false, 260);
        new SlopeWall(CVector2D(440, 550), true, 260);

        new Bumper(CVector2D(780, 790), true);

        //小型壁
        new Wall(CVector2D(1395, 953), 30, 290);

        new SlopeWall(CVector2D(400, 0), true, 300);
        new SlopeWall(CVector2D(1520, 0), false, 300);

        new SlopeWall(CVector2D(499, 808), true, 335);
        new SlopeWall(CVector2D(1393, 823), false, 305);

        //中央
        new Flipper(CVector2D(800, 980), true);
        new Flipper(CVector2D(1120, 980), false);

        //new LifeItem(CVector2D(500, 450), "Omu");
        //new LifeItem(CVector2D(1250, 300), "Cake");

        new KeyItem(CVector2D(960, 600));
        new Goal(CVector2D(960, 202));
    }
    else if (m_stage == 3)
    {
        new Player(CVector2D(960, 400));

        new Wall(CVector2D(225, 620));
        new Wall(CVector2D(1695, 620));

        //小型壁
        new Wall(CVector2D(1395, 953), 30, 290);

        new SlopeWall(CVector2D(499, 808), true, 335);
        new SlopeWall(CVector2D(1393, 823), false, 305);

        new SlopeWall(CVector2D(400, 905), true, 380);
        new SlopeWall(CVector2D(1393, 970), false, 300);

        //中央
        new Flipper(CVector2D(800, 980), true);
        new Flipper(CVector2D(1120, 980), false);

        new KeyItem(CVector2D(960, 600));
        new Goal(CVector2D(960, 300));
    }
}

void::Game::Update()
{
    //ボールがいない かつ まだ復活処理をしていない
    if (!Base::FindObject(eType_Player) && !m_isRespawning)
    {
        // ボールが存在しないとき、残機が1減る
        m_lives--;
        m_isRespawning = true;

        if (m_lives > 0)
        {
            //new Player(CVector2D(960, 400));
            new Player(CVector2D(1440, 960));
            m_isRespawning = false;
        }
        else
        {
            // ゲームオーバー処理
            Base::KillAll();
            new Result(false);
            //return でGameの更新を終了
            return;
        }
    }
}
void Game::Draw()
{
    OutputDebugString(std::to_string(m_lives).c_str());
    OutputDebugString("\n");

    if (m_lives >= 1)//残機一個目
    {
        m_lifeImg.SetPos(CVector2D(64, 64));//y1000
        m_lifeImg.Draw();
    }
    else
    {
        m_lostImg.SetPos(CVector2D(64, 64));
        m_lostImg.Draw();
    }
    if (m_lives >= 2)//残機二個目
    {
        m_lifeImg.SetPos(CVector2D(104, 64));//y1000
        m_lifeImg.Draw();
    }
    else
    {
        m_lostImg.SetPos(CVector2D(104, 64));
        m_lostImg.Draw();
    }
    if (m_lives >= 3)//残機三個目
    {
        m_lifeImg.SetPos(CVector2D(144, 64));
        m_lifeImg.Draw();
    }
    else
    {
        m_lostImg.SetPos(CVector2D(144, 64));
        m_lostImg.Draw();
    }
}
void Game::RecoverLife()
{
    if (m_lives < 3)
    {
        m_lives += 1;
    }
}
void Game::AcquireKey()
{
    m_hasKey = true;
}
bool Game::HasKey() const
{
    return m_hasKey;
}
int Game::GetStage() const
{
    return m_stage;
}
void Game::RequestStageTransition()
{
    m_isStageTransitionRequested = true;//ステージ移動予約
}
void Game::ProcessStageTransition()
{
    if (!m_isStageTransitionRequested) return;//切り替え要求がなければ何もしない

    int stage = m_stage;//現在のステージ番号を保存

    m_isStageTransitionRequested = false;

    Base::KillAll();//今のステージのオブジェクトを消す準備

    if (stage < 3)
    {
        new Game(stage + 1);//次のステージを生成
    }
    else
    {
        new Result(true);//最終クリア
    }
}
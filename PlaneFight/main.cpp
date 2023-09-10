#include "stdafx.h"
#include "DealObject.h"
#include "Tools.h"
#include "Game.h"

int main(){

	clock_t start_time = 0;

	srand((unsigned int)time(NULL));
	
	InitGame();
	LoadImages();
	
	initgraph(WIDTH, HEIGHT);
	GameStart();
	BeginBatchDraw();
	
	while (1)
	{
		start_time = clock();
			
		//绘制游戏图形
		drawAlpha(&Img_temp,0,0,&Img_bk);
		putimage(0, 0, &Img_temp);
		DrawPlane();
		DrawAmmo();
		DrawINTF();

		//创建游戏角色
		CreatEnemy();
		CreatSupply();
		CreatBullet();
		
		//游戏角色移动
		PlayerMove();
		EnemyMove();
		SupplyMove();
		BulletMove();

		//游戏角色互动
		PlaneFight();
		CrashPlane();
		GetSupply();

		Pause();
		LevelChack();
		Destroy();

		switch (GameOver())
		{
		case RESUME:
			break;
		case AGAIN:
			InitGame();
			break;
		case GAMEOVER:
			goto END;
			break;
		default:
			break;
		}

		Textout();//必须放在绘图函数之后防止被图层覆盖
		CtrlFPS(start_time);
		FlushBatchDraw();
	}
	END:
	EndBatchDraw();
	closegraph();
	return 0;
}










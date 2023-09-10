#include "stdafx.h"
#include "DealObject.h"
#include "Tools.h"
#include "Game.h"

IMAGE Img_temp;
IMAGE Img_bk;
IMAGE Img_logo;
IMAGE Img_buttons_nor[4];
IMAGE Img_buttons_pressed[2];
IMAGE Img_states[2]; 
IMAGE Img_bullets[2];
IMAGE Img_supplys[2];
IMAGE Img_plane[2];
IMAGE Img_plane_destroy[4];
IMAGE Img_enemya;
IMAGE Img_enemya_destroy[4];
IMAGE Img_enemyb[2];
IMAGE Img_enemyb_destroy[4];
IMAGE Img_enemyc[3];
IMAGE Img_enemyc_destroy[6];

Game Mygame;
bool ResumeBottonDown = false;

void InitGame(){
	//初始化游戏结构体
	Mygame.gamelevel = 1;
	Mygame.score = 0;
	Mygame.enemynum = 10;
	Mygame.enemyPCT1 = 80;
	Mygame.enemyPCT2 = 100;
	Mygame.speedPCT = 30;
	Mygame.supplyPCT1 = 10;
	Mygame.supplyPCT2 = 20;
	Mygame.FPS = 0;

	//初始化战机结构体
	Plane.HP = 5;
	Plane.type = PLANE;
	Plane.speed = PLANESPEED;
	Plane.bomb_supply = 0;
	Plane.bullet_supply = 0;
	Plane.width = PLANEW;
	Plane.height = PLANEH;
	Plane.x = (WIDTH - Plane.width) / 2;
	Plane.y = HEIGHT / 3 * 2;
	Plane.state = 0;
	Plane.statemax = 6;
	memset(Plane.cnt, 0, sizeof(Plane.cnt));

	int i = 0;
	//初始化敌机结构体数组
	for (i = 0; i < ENEMYNUMAX; i++)
	{
		//将敌机初始化为“完全摧毁”状态
		Enemys[i].statemax = DESTROY;
		Enemys[i].state = Enemys[i].statemax + 1;
		memset(Enemys[i].cnt, 0, sizeof(Enemys[i].cnt));
	}

	//初始化补给、子弹的结构体数组
	for (i = 0; i < SUPPLYNUM; i++)
	{
		Supplys[i].isExist = false;
		Supplys[i].speed = SUPPLYSPEED;
	}
	for (i = 0; i < BULLETNUM; i++)
	{
		Bullets[i].isExist = false;
		Bullets[i].speed = BULLETSPEED;
		Bullets[i].width = BULLETW;
		Bullets[i].height = BULLETH;
	}
}

void LoadImages(){

	//加载背景图片
	loadimage(&Img_bk, TEXT("res/background.png"), WIDTH, HEIGHT);
	loadimage(&Img_temp, TEXT("res/background.png"), WIDTH, HEIGHT);

	//加载按钮图片
	loadimage(&Img_buttons_nor[0], TEXT("res/pause_nor.png"), BUTTONSW, BUTTONSH);
	loadimage(&Img_buttons_nor[1], TEXT("res/resume_nor.png"), BUTTONSW, BUTTONSH);
	loadimage(&Img_buttons_nor[2], TEXT("res/again.png"), AGAINW, AGAINH);
	loadimage(&Img_buttons_nor[3], TEXT("res/gameover.png"), AGAINW, AGAINH);
	loadimage(&Img_buttons_pressed[0], TEXT("res/pause_pressed.png"), BUTTONSW, BUTTONSH);
	loadimage(&Img_buttons_pressed[1], TEXT("res/resume_pressed.png"), BUTTONSW, BUTTONSH);


	//加载一些杂七杂八的图片
	loadimage(&Img_logo, TEXT("res/logo.png"), LOGOW, LOGOH);
	loadimage(&Img_states[0], TEXT("res/life.png"), LIFEW, LIFEH);
	loadimage(&Img_states[1], TEXT("res/bomb.png"), BOMBW, BOMBH);
	loadimage(&Img_bullets[0], TEXT("res/bullet1.png"), BULLETW, BULLETH);
	loadimage(&Img_bullets[1], TEXT("res/bullet2.png"), BULLETW, BULLETH);
	loadimage(&Img_supplys[0], TEXT("res/bullet_supply.png"), BULLET_SUPPLYW, BULLET_SUPPLYH);
	loadimage(&Img_supplys[1], TEXT("res/bomb_supply.png"), BULLET_SUPPLYW, BULLET_SUPPLYH);

	//加载战机
	loadimage(&Img_plane[0], TEXT("res/me1.png"), PLANEW, PLANEH);
	loadimage(&Img_plane[1], TEXT("res/me2.png"), PLANEW, PLANEH);
	loadimage(&Img_plane_destroy[0], TEXT("res/me_destroy_1.png"), PLANEW, PLANEH);
	loadimage(&Img_plane_destroy[1], TEXT("res/me_destroy_2.png"), PLANEW, PLANEH);
	loadimage(&Img_plane_destroy[2], TEXT("res/me_destroy_3.png"), PLANEW, PLANEH);
	loadimage(&Img_plane_destroy[3], TEXT("res/me_destroy_4.png"), PLANEW, PLANEH);

	//ENEMYA
	loadimage(&Img_enemya, TEXT("res/enemy1.png"), ENEMYAW, ENEMYAH);
	loadimage(&Img_enemya_destroy[0], TEXT("res/enemy1_down1.png"), ENEMYA_DESTROYW, ENEMYA_DESTROYH);
	loadimage(&Img_enemya_destroy[1], TEXT("res/enemy1_down2.png"), ENEMYA_DESTROYW, ENEMYA_DESTROYH);
	loadimage(&Img_enemya_destroy[2], TEXT("res/enemy1_down3.png"), ENEMYA_DESTROYW, ENEMYA_DESTROYH);
	loadimage(&Img_enemya_destroy[3], TEXT("res/enemy1_down4.png"), ENEMYA_DESTROYW, ENEMYA_DESTROYH);

	//ENEMYB
	loadimage(&Img_enemyb[0], TEXT("res/enemy2.png"), ENEMYBW, ENEMYBH);
	loadimage(&Img_enemyb[1], TEXT("res/enemy2_hit.png"), ENEMYBW, ENEMYBH);
	loadimage(&Img_enemyb_destroy[0], TEXT("res/enemy2_down1.png"), ENEMYB_DESTROYW, ENEMYB_DESTROYH);
	loadimage(&Img_enemyb_destroy[1], TEXT("res/enemy2_down2.png"), ENEMYB_DESTROYW, ENEMYB_DESTROYH);
	loadimage(&Img_enemyb_destroy[2], TEXT("res/enemy2_down3.png"), ENEMYB_DESTROYW, ENEMYB_DESTROYH);
	loadimage(&Img_enemyb_destroy[3], TEXT("res/enemy2_down4.png"), ENEMYB_DESTROYW, ENEMYB_DESTROYH);

	//ENEMYC
	loadimage(&Img_enemyc[0], TEXT("res/enemy3_n1.png"), ENEMYCW, ENEMYCH);
	loadimage(&Img_enemyc[1], TEXT("res/enemy3_n2.png"), ENEMYCW, ENEMYCH);
	loadimage(&Img_enemyc[2], TEXT("res/enemy3_hit.png"), ENEMYCW, ENEMYCH);
	loadimage(&Img_enemyc_destroy[0], TEXT("res/enemy3_down1.png"), ENEMYC_DESTROYW, ENEMYC_DESTROYH);
	loadimage(&Img_enemyc_destroy[1], TEXT("res/enemy3_down2.png"), ENEMYC_DESTROYW, ENEMYC_DESTROYH);
	loadimage(&Img_enemyc_destroy[2], TEXT("res/enemy3_down3.png"), ENEMYC_DESTROYW, ENEMYC_DESTROYH);
	loadimage(&Img_enemyc_destroy[3], TEXT("res/enemy3_down4.png"), ENEMYC_DESTROYW, ENEMYC_DESTROYH);
	loadimage(&Img_enemyc_destroy[4], TEXT("res/enemy3_down5.png"), ENEMYC_DESTROYW, ENEMYC_DESTROYH);
	loadimage(&Img_enemyc_destroy[5], TEXT("res/enemy3_down6.png"), ENEMYC_DESTROYW, ENEMYC_DESTROYH);

}

void DrawPlane(){

	int i = 0;

	//绘制战机
	switch (Plane.state)
	{
	case NORMAL1://普通状态
		drawAlpha(&Img_temp, Plane.x, Plane.y, &Img_plane[0]);
		break;
	case NORMAL2://向前移动，加速状态
		drawAlpha(&Img_temp, Plane.x, Plane.y, &Img_plane[1]);
		//松开按键10帧后回到普通状态
		if (Framer(&Plane.cnt[NORMAL2], 10))
		{
			Plane.state = NORMAL1;
		}
		break;
	default:
		break;
	}

	//绘制敌机
	for (i = 0; i < Mygame.enemynum; i++)
	{
		//ENEMYA
		if (Enemys[i].type == ENEMYA && Enemys[i].state == NORMAL1)
		{
			drawAlpha(&Img_temp, Enemys[i].x, Enemys[i].y, &Img_enemya);
		}

		//ENEMYB
		if (Enemys[i].type == ENEMYB)
		{
			switch (Enemys[i].state)
			{
			case NORMAL1:
				drawAlpha(&Img_temp, Enemys[i].x, Enemys[i].y, &Img_enemyb[0]);
				break;
			case UNDERATTACK://受击状态
				drawAlpha(&Img_temp, Enemys[i].x, Enemys[i].y, &Img_enemyb[1]);
				if (Framer(&Enemys[i].cnt[UNDERATTACK], 10))
				{
					Enemys[i].state = NORMAL1;
				}
				break;
			default:
				break;
			}
		}

		//ENEMYC
		if (Enemys[i].type == ENEMYC)
		{
			switch (Enemys[i].state)
			{
			case NORMAL1:
				drawAlpha(&Img_temp, Enemys[i].x, Enemys[i].y, &Img_enemyc[0]);
				if (Framer(&Enemys[i].cnt[NORMAL1], 10))
				{
					Enemys[i].state = NORMAL2;
				}
				break;
			case NORMAL2:
				drawAlpha(&Img_temp, Enemys[i].x, Enemys[i].y, &Img_enemyc[1]);
				if (Framer(&Enemys[i].cnt[NORMAL2], 10))
				{
					Enemys[i].state = NORMAL1;
				}
				break;
			case UNDERATTACK:
				drawAlpha(&Img_temp, Enemys[i].x, Enemys[i].y, &Img_enemyc[2]);
				if (Framer(&Enemys[i].cnt[UNDERATTACK], 10))
				{
					Enemys[i].state = NORMAL1;
				}
				break;
			default:
				break;
			}
		}
	}//end of for

	putimage(0, 0, &Img_temp);
}

void DrawAmmo(){

	int i = 0;

	//绘制子弹
	for (i = 0; i < BULLETNUM; i++)
	{
		if (Bullets[i].isExist)
		{
			if (Bullets[i].type == BULLET1)
			{
				drawAlpha(&Img_temp, Bullets[i].x, Bullets[i].y, &Img_bullets[0]);
			}
			else
			{
				drawAlpha(&Img_temp, Bullets[i].x, Bullets[i].y, &Img_bullets[1]);
			}

		}
	}//end of for

	//绘制空投补给
	for (i = 0; i < SUPPLYNUM; i++)
	{
		if (Supplys[i].isExist)
		{
			if (Supplys[i].type == BULLET_SUPPLY)
			{
				drawAlpha(&Img_temp, Supplys[i].x, Supplys[i].y, &Img_supplys[0]);
			}
			else
			{
				drawAlpha(&Img_temp, Supplys[i].x, Supplys[i].y, &Img_supplys[1]);
			}

		}
	}//end of for

	putimage(0, 0, &Img_temp);
}

void DrawINTF(){
	int i = 0;
	static int cnt = 0;

	//暂停按钮
	drawAlpha(&Img_temp, SPACING, SPACING, &Img_buttons_nor[0]);

	//继续按钮
	if (ResumeBottonDown)
	{
		if (!Framer(&cnt, 12))
		{
			//继续按钮被按下
			drawAlpha(&Img_temp, BUTTONSW + SPACING, SPACING, &Img_buttons_pressed[1]);
		}
		else
		{
			ResumeBottonDown = false;
		}
	}
	else
	{
		//继续按钮
		drawAlpha(&Img_temp, BUTTONSW + SPACING, SPACING, &Img_buttons_nor[1]);
	}


	//生命值
	for (i = 1; i <= Plane.HP; i++)
	{
		drawAlpha(&Img_temp, WIDTH - i * (LIFEW + SPACING), 10, &Img_states[0]);
	}
	//炸弹量
	for (i = 1; i <= Plane.bomb_supply; i++)
	{
		drawAlpha(&Img_temp, 10, HEIGHT - TEXT5 - i * (BOMBH + SPACING), &Img_states[1]);
	}

	putimage(0, 0, &Img_temp);
}

void Textout(){

	wchar_t text[50] = { 0 };

	settextstyle(TEXT4, 0, TEXT("微软雅黑"));
	//得分
	swprintf(text, TEXT("SCORE : %-d"), Mygame.score);
	outtextxy(BUTTONSW * 2 + SPACING * 2, SPACING, text);
	//游戏等级
	swprintf(text, TEXT("LEVEL : %-d"), Mygame.gamelevel);
	outtextxy(WIDTH - textwidth(text) - SPACING, HEIGHT - textheight(text) - SPACING, text);
	//FPS
	settextstyle(TEXT5, 0, TEXT("黑体"));
	swprintf_s(text, TEXT("FPS:%d"), Mygame.FPS);
	outtextxy(SPACING, HEIGHT - textheight(text) - SPACING, text);
}

void PlayMusic(int type){

	switch (type)
	{
	case GAMESTART:
		//重复播放BGM		
		mciSendString(TEXT("open res/game_music.mp3 alias bgm"), 0, 0, 0);
		mciSendString(TEXT("setaudio bgm volume to 500"), 0, 0, 0);//将BGM音量调小（阈值0-1000）
		mciSendString(TEXT("play bgm repeat"), 0, 0, 0);
		//重复播放子弹音效	
		mciSendString(TEXT("open res/bullet.mp3 alias bullet"), 0, 0, 0);
		mciSendString(TEXT("play bullet repeat"), 0, 0, 0);
		break;
	case BUTTON:
		mciSendString(TEXT("close button"), 0, 0, 0);
		mciSendString(TEXT("open res/button.mp3 alias button"), 0, 0, 0);
		mciSendString(TEXT("play button"), 0, 0, 0);
		break;
	case ENEMYA_DOWN:
		mciSendString(TEXT("close enemy1_down"), 0, 0, 0);
		mciSendString(TEXT("open res/enemy1_down.mp3 alias enemy1_down"), 0, 0, 0);
		mciSendString(TEXT("play enemy1_down"), 0, 0, 0);
		break;
	case ENEMYB_DOWN:
		mciSendString(TEXT("close enemy2_down"), 0, 0, 0);
		mciSendString(TEXT("open res/enemy2_down.mp3 alias enemy2_down"), 0, 0, 0);
		mciSendString(TEXT("play enemy2_down"), 0, 0, 0);
		break;
	case ENEMYC_DOWN:
		mciSendString(TEXT("close enemy3_down"), 0, 0, 0);
		mciSendString(TEXT("open res/enemy3_down.mp3 alias enemy3_down"), 0, 0, 0);
		mciSendString(TEXT("play enemy3_down"), 0, 0, 0);
		break;
	case ENEMYC_FLYING:
		mciSendString(TEXT("close enemy3_flying"), 0, 0, 0);
		mciSendString(TEXT("open res/enemy3_flying.mp3 alias enemy3_flying"), 0, 0, 0);
		mciSendString(TEXT("play enemy3_flying"), 0, 0, 0);
		break;
	case GET_BULLET:
		mciSendString(TEXT("close get_bullet"), 0, 0, 0);
		mciSendString(TEXT("open res/get_bullet.mp3 alias get_bullet"), 0, 0, 0);
		mciSendString(TEXT("play get_bullet"), 0, 0, 0);
		break;
	case GET_BOMB:
		mciSendString(TEXT("close get_bomb"), 0, 0, 0);
		mciSendString(TEXT("open res/get_bomb.mp3 alias get_bomb"), 0, 0, 0);
		mciSendString(TEXT("play get_bomb"), 0, 0, 0);
		break;
	case ME_DOWN:
		mciSendString(TEXT("close me_down"), 0, 0, 0);
		mciSendString(TEXT("open res/me_down.mp3 alias me_down"), 0, 0, 0);
		mciSendString(TEXT("play me_down"), 0, 0, 0);
		break;
	case SUPPLY:
		mciSendString(TEXT("close supply"), 0, 0, 0);
		mciSendString(TEXT("open res/supply.mp3 alias supply"), 0, 0, 0);
		mciSendString(TEXT("play supply"), 0, 0, 0);
		break;
	case UPGRADE:
		mciSendString(TEXT("close upgrade"), 0, 0, 0);
		mciSendString(TEXT("open res/upgrade.mp3 alias upgrade"), 0, 0, 0);
		mciSendString(TEXT("play upgrade"), 0, 0, 0);
		break;
	case USE_BOMB:
		mciSendString(TEXT("close use_bomb"), 0, 0, 0);
		mciSendString(TEXT("open res/use_bomb.mp3 alias use_bomb"), 0, 0, 0);
		mciSendString(TEXT("play use_bomb"), 0, 0, 0);
		break;
	case PAUSE:
		mciSendString(TEXT("pause bgm"), 0, 0, 0);
		mciSendString(TEXT("pause bullet"), 0, 0, 0);
		break;
	case RESUME:
		mciSendString(TEXT("resume bgm"), 0, 0, 0);
		mciSendString(TEXT("resume bullet"), 0, 0, 0);
		break;
	case GAMEOVER:
		mciSendString(TEXT("close bgm"), 0, 0, 0);
		mciSendString(TEXT("close bullet"), 0, 0, 0);
		mciSendString(TEXT("close button"), 0, 0, 0);
		mciSendString(TEXT("close enemy1_down"), 0, 0, 0);
		mciSendString(TEXT("close enemy2_down"), 0, 0, 0);
		mciSendString(TEXT("close enemy3_down"), 0, 0, 0);
		mciSendString(TEXT("close enemy3_flying"), 0, 0, 0);
		mciSendString(TEXT("close get_bullet"), 0, 0, 0);
		mciSendString(TEXT("close get_bomb"), 0, 0, 0);
		mciSendString(TEXT("close me_down"), 0, 0, 0);
		mciSendString(TEXT("close supply"), 0, 0, 0);
		mciSendString(TEXT("close upgrade"), 0, 0, 0);
		mciSendString(TEXT("close use_bomb"), 0, 0, 0);
		break;
	default:
		break;
	}

}

void Pause(){

	clock_t ts = 0;
	
	//两个按钮的坐标
	int x1 = SPACING;
	int y1 = SPACING;
	int x2 = BUTTONSW + SPACING;
	int y2 = SPACING;

	//接受鼠标消息
	ExMessage msg;
	bool pause, resume;
	peekmessage(&msg, EX_MOUSE);
	//点击暂停按钮
	pause = msg.message == WM_LBUTTONDOWN && msg.x >= x1 && msg.y >= y1 && msg.x <= x1 + BUTTONSW && msg.y <= y1 + BUTTONSH;
	//点击继续按钮
	resume = msg.message == WM_LBUTTONDOWN && msg.x >= x2 && msg.y >= y2 && msg.x <= x2 + BUTTONSW && msg.y <= y2 + BUTTONSH;

	if (pause)
	{
		PlayMusic(BUTTON);
		PlayMusic(PAUSE);

		//暂停按钮被按下
		drawAlpha(&Img_temp, SPACING, SPACING, &Img_buttons_pressed[0]);
		putimage(0, 0, &Img_temp);
		ts = clock();//记录按钮按下的时刻，50ms后弹起
		FlushBatchDraw();

		wchar_t text[20] = TEXT("游戏暂停");
		settextstyle(TEXT3, 0, TEXT("微软雅黑"));
		do
		{
			if (Timer(&ts, 50))//每50ms刷新一帧
			{
				drawAlpha(&Img_temp, SPACING, SPACING, &Img_buttons_nor[0]);
				putimage(0, 0, &Img_temp);
				outtextxy((WIDTH - textwidth(text)) / 2, HEIGHT / 3 - textheight(text) / 2, text);
				FlushBatchDraw();
			}

			peekmessage(&msg, EX_MOUSE);
			resume = msg.message == WM_LBUTTONDOWN && msg.x >= x2 && msg.y >= y2 && msg.x <= x2 + BUTTONSW && msg.y <= y2 + BUTTONSH;
		} while (!resume);
	}//end of if

	if (resume)
	{
		PlayMusic(BUTTON);
		PlayMusic(RESUME);
		//继续按钮被按下
		ResumeBottonDown = true;
	}

}

void LevelChack(){

	//查看是否需要升级，不需升级直接返回
	switch (Mygame.gamelevel)
	{
	case 1:
		if (Mygame.score >= 1000)
		{
			Mygame.gamelevel = 2;
			break;
		}
		return;
	case 2:
		if (Mygame.score >= 5000)
		{
			Mygame.gamelevel = 3;
			break;
		}
		return;
	case 3:
		if (Mygame.score >= 20000)
		{
			Mygame.gamelevel = 4;
			break;
		}
		return;
	case 4:
		if (Mygame.score >= 50000)
		{
			Mygame.gamelevel = 5;
			break;
		}
		return;
	default:
		return;
	}//end of switch

	PlayMusic(UPGRADE);

	//升级后改变游戏难度
	switch (Mygame.gamelevel)
	{
	case 2:
		Mygame.enemynum = 15;
		Mygame.enemyPCT1 = 60;
		Mygame.enemyPCT2 = 100;
		Mygame.speedPCT = 50;
		Mygame.supplyPCT1 = 10;
		Mygame.supplyPCT2 = 20;
		break;
	case 3:
		Mygame.enemynum = 20;
		Mygame.enemyPCT1 = 60;
		Mygame.enemyPCT2 = 98;
		Mygame.speedPCT = 50;
		Mygame.supplyPCT1 = 10;
		Mygame.supplyPCT2 = 20;
		break;
	case 4:
		Mygame.enemynum = 25;
		Mygame.enemyPCT1 = 50;
		Mygame.enemyPCT2 = 95;
		Mygame.speedPCT = 60;
		Mygame.supplyPCT1 = 15;
		Mygame.supplyPCT2 = 30;
		break;
	case 5:
		Mygame.enemynum = 30;
		Mygame.enemyPCT1 = 40;
		Mygame.enemyPCT2 = 90;
		Mygame.speedPCT = 60;
		Mygame.supplyPCT1 = 20;
		Mygame.supplyPCT2 = 40;
		break;
	default:
		break;
	}//end of switch

}

void GameStart(){

	int textsize = TEXT3 / 6 * 5;
	int step = -1;
	wchar_t text[50];
	clock_t ts = 0;

	setbkmode(TRANSPARENT);
	BeginBatchDraw();
	
	do
	{
		if (Timer(&ts, 50))
		{
			//绘制背景和logo
			drawAlpha(&Img_temp, 0, 0, &Img_bk);
			drawAlpha(&Img_temp, (WIDTH - LOGOW) / 2, HEIGHT / 10, &Img_logo);
			putimage(0, 0, &Img_temp);

			//显示操作说明
			settextstyle(TEXT2, 0, TEXT("华文琥珀"));
			settextcolor(RGB(118, 123, 124));
			swprintf_s(text, TEXT("%s"), TEXT("W、S、A、D移动"));
			outtextxy((WIDTH - textwidth(text)) / 2, HEIGHT / 5 * 2, text);
			swprintf_s(text, TEXT("%s"), TEXT("空格键请求轰炸"));
			outtextxy((WIDTH - textwidth(text)) / 2, HEIGHT / 5 * 2 + textheight(text), text);

			//动态显示开始游戏的字样
			settextstyle(textsize, 0, TEXT("微软雅黑"));
			settextcolor(BLACK);
			swprintf_s(text, TEXT("%s"), TEXT("按空格键开始游戏！"));
			outtextxy((WIDTH - textwidth(text)) / 2, HEIGHT / 3 * 2 - textheight(text) / 2, text);

			if (textsize >= TEXT3 || textsize <= TEXT3 / 6 * 5)
			{
				step = -step;
			}
			textsize += step;

			FlushBatchDraw();
		}
		
	} while (!GetAsyncKeyState(VK_SPACE));

	EndBatchDraw();
	PlayMusic(GAMESTART);
	
}

int GameOver(){

	clock_t ts = 0;

	if (Plane.state <= Plane.statemax)
	{
		return RESUME;
	}

	mciSendString(TEXT("close bgm"), 0, 0, 0);
	mciSendString(TEXT("close bullet"), 0, 0, 0);

	//两个按钮的位置
	int x1 = (WIDTH - AGAINW) / 2;
	int y1 = HEIGHT / 4;
	int x2 = (WIDTH - AGAINW) / 2;
	int y2 = y1 + AGAINH + 20;

	//绘制两个按钮
	drawAlpha(&Img_temp, x1, y1, &Img_buttons_nor[2]);
	drawAlpha(&Img_temp, x2, y2, &Img_buttons_nor[3]);
	putimage(0, 0, &Img_temp);

	//接受鼠标消息，死循环等待用于点击
	ExMessage msg;
	bool again, gameover;
	do
	{
		if (Timer(&ts, 50))
		{
			//每50ms刷新一次画面，使窗口实现重绘
			FlushBatchDraw();
		}
		peekmessage(&msg, EX_MOUSE);
		again = (msg.message == WM_LBUTTONDOWN && msg.x >= x1 && msg.y >= y1 && msg.x <= x1 + AGAINW && msg.y <= y1 + AGAINH);
		gameover = (msg.message == WM_LBUTTONDOWN && msg.x >= x2 && msg.y >= y2 && msg.x <= x2 + AGAINW && msg.y <= y2 + AGAINH);
	} while (!again && !gameover);

	//结束？？？继续？？？
	if (again)
	{
		PlayMusic(BUTTON);
		PlayMusic(GAMESTART);
		return AGAIN;
	}
	else
	{
		PlayMusic(BUTTON);
		//关闭所有音乐
		Sleep(500);//休眠半秒，等待音乐播放完毕
		PlayMusic(GAMEOVER);
		return GAMEOVER;
	}
}




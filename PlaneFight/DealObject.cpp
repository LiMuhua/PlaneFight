#include "stdafx.h"
#include "DealObject.h"
#include "Tools.h"
#include "Game.h"

Aircraft Plane;
Aircraft Enemys[ENEMYNUMAX];
Ammo Supplys[SUPPLYNUM];
Ammo Bullets[BULLETNUM];

void PlayerMove(){

	if (Plane.state >= DESTROY)
	{
		return;
	}

	if (GetAsyncKeyState('W') || GetAsyncKeyState(VK_UP))
	{
		if (Plane.y > 0)
		{
			Plane.y -= Plane.speed;
			Plane.state = NORMAL2;
		}
	}
	if (GetAsyncKeyState('S') || GetAsyncKeyState(VK_DOWN))
	{
		if (Plane.y < HEIGHT - Plane.height)
		{
			Plane.y += Plane.speed;
		}
	}
	if (GetAsyncKeyState('A') || GetAsyncKeyState(VK_LEFT))
	{
		if (Plane.x > -(Plane.width / 2 - 5))//此处-5是微调飞机的位置
		{
			Plane.x -= Plane.speed;
		}
	}
	if (GetAsyncKeyState('D') || GetAsyncKeyState(VK_RIGHT))
	{
		if (Plane.x < WIDTH - Plane.width / 2 - 5)
		{
			Plane.x += Plane.speed;
		}
	}
	if (GetAsyncKeyState(VK_SPACE) && Plane.bomb_supply > 0)
	{
		Bombing();
	}

}

void Bombing(){

	int i = 0;
	static clock_t ts = 0;
	//2秒钟的延时避免了按一次空格连续使用轰炸
	if (!Timer(&ts, 2000))
	{
		return;
	}

	PlayMusic(USE_BOMB);
	//摧毁存活的所有敌机
	for (i = 0; i < Mygame.enemynum; i++)
	{
		if (Enemys[i].state < DESTROY)
		{
			Enemys[i].state = DESTROY;
		}
	}
	Plane.bomb_supply--;
}

void CreatEnemy(){

	int i = 0;
	int randnum = 0;
	static clock_t ts = 0;

	//每半秒钟产生一架敌机
	if (!Timer(&ts, 500))
	{
		return;
	}

	for (i = 0; i < Mygame.enemynum; i++)
	{
		//必须是完全消失的敌机（爆炸动画播放完毕）
		if (Enemys[i].state == Enemys[i].statemax + 1)
		{
			Enemys[i].state = NORMAL1;
			//设置敌机类型，并根据类型设置其他属性
			randnum = rand() % 100;
			if (randnum >= 0 && randnum < Mygame.enemyPCT1)
			{
				Enemys[i].type = ENEMYA;
				Enemys[i].HP = 1;
				Enemys[i].width = ENEMYAW;
				Enemys[i].height = ENEMYAH;
				Enemys[i].statemax = 6;
				Enemys[i].x = rand() % (WIDTH - Enemys[i].width);
				Enemys[i].y = -Enemys[i].height;
			}
			else if (randnum >= Mygame.enemyPCT1 && randnum < Mygame.enemyPCT2)
			{
				Enemys[i].type = ENEMYB;
				Enemys[i].HP = 3;
				Enemys[i].width = ENEMYBW;
				Enemys[i].height = ENEMYBH;
				Enemys[i].statemax = 6;
				Enemys[i].x = rand() % (WIDTH - Enemys[i].width);
				Enemys[i].y = -Enemys[i].height;
			}
			else
			{
				Enemys[i].type = ENEMYC;
				Enemys[i].HP = 8;
				Enemys[i].width = ENEMYCW;
				Enemys[i].height = ENEMYCH;
				Enemys[i].statemax = 8;
				Enemys[i].x = rand() % (WIDTH - Enemys[i].width);
				Enemys[i].y = -Enemys[i].height;
				PlayMusic(ENEMYC_FLYING);
			}

			//设置敌机速度
			randnum = rand() % 100;
			switch (Enemys[i].type)
			{
			case ENEMYA:
				if (randnum >= 0 && randnum < Mygame.speedPCT)
				{
					Enemys[i].speed = ENEMYASPEED2;
				}
				else
				{
					Enemys[i].speed = ENEMYASPEED1;
				}
				break;
			case ENEMYB:
				if (randnum >= 0 && randnum < Mygame.speedPCT)
				{
					Enemys[i].speed = ENEMYBSPEED2;
				}
				else
				{
					Enemys[i].speed = ENEMYBSPEED1;
				}
				break;
			case ENEMYC:
				Enemys[i].speed = ENEMYCSPEED;
				break;
			default:
				break;
			}//end of switch

			return;
		}//end of if (Enemys[i].state == Enemys[i].statemax + 1)
	}//end of for

}

void CreatBullet(){

	int i = 0;
	int offset = 25;//两排子弹的偏移量
	static clock_t ts = 0;

	//控制先后发射的子弹的间距
	if (!Timer(&ts, 250))
	{
		return;
	}

	if (Plane.bullet_supply != 0)
	{
		//弹药补给持续20秒
		if (clock() - Plane.bullet_supply >= 20000)
		{
			Plane.bullet_supply = 0;
		}

		//获得弹药补给发射两排子弹
		for (size_t k = 0; k < 2; k++)
		{
			for (i = 0; i < BULLETNUM; i++)
			{
				if (!Bullets[i].isExist)
				{
					Bullets[i].isExist = true;
					Bullets[i].type = BULLET2;
					Bullets[i].x = Plane.x + Plane.width / 2 + offset;
					Bullets[i].y = Plane.y + 5;
					offset = -offset;
					break;
				}
			}
		}//end of for	
	}//end of if
	else
	{
		for (i = 0; i < BULLETNUM; i++)
		{
			if (!Bullets[i].isExist)
			{
				Bullets[i].isExist = true;
				Bullets[i].type = BULLET1;
				Bullets[i].x = Plane.x + Plane.width / 2;
				Bullets[i].y = Plane.y + 5;
				return;
			}
		}
	}//end of else
}

void CreatSupply(){

	int i = 0;
	int randnum = rand() % 100;
	static clock_t ts = 0;

	//每过3秒有几率产生一次空投
	if (!Timer(&ts, 3000) || randnum >= Mygame.supplyPCT2)
	{
		return;
	}

	PlayMusic(SUPPLY);

	for (i = 0; i < SUPPLYNUM; i++)
	{
		if (!Supplys[i].isExist)
		{
			Supplys[i].isExist = true;
			//空投补给类型随机
			if (randnum >= 0 && randnum < Mygame.supplyPCT1)
			{
				Supplys[i].type = BULLET_SUPPLY;
				Supplys[i].width = BULLET_SUPPLYW;
				Supplys[i].height = BULLET_SUPPLYH;
				Supplys[i].x = rand() % (WIDTH - Supplys[i].width);
				Supplys[i].y = -Supplys[i].height;
			}
			else if (randnum >= Mygame.supplyPCT1 && randnum < Mygame.supplyPCT2)
			{
				Supplys[i].type = BOMB_SUPPLY;
				Supplys[i].width = BOMB_SUPPLYW;
				Supplys[i].height = BOMB_SUPPLYH;
				Supplys[i].x = rand() % (WIDTH - Supplys[i].width);
				Supplys[i].y = -Supplys[i].height;
			}
			return;
		}//end of if
	}//end of for
}

void EnemyMove(){

	int i = 0;

	for (i = 0; i < Mygame.enemynum; i++)
	{
		if (Enemys[i].state < DESTROY)
		{
			Enemys[i].y += Enemys[i].speed;
			if (Enemys[i].y > HEIGHT)
			{
				Enemys[i].state = Enemys[i].statemax + 1;
			}
		}
	}
}

void BulletMove(){

	int i = 0;

	for (i = 0; i < BULLETNUM; i++)
	{
		if (Bullets[i].isExist)
		{
			Bullets[i].y -= Bullets[i].speed;
			if (Bullets[i].y <= -Bullets[i].height)
			{
				Bullets[i].isExist = false;
			}
		}

	}
}

void SupplyMove(){

	int i = 0;

	for (i = 0; i < SUPPLYNUM; i++)
	{
		if (Supplys[i].isExist)
		{
			Supplys[i].y += Supplys[i].speed;
			if (Supplys[i].y >= HEIGHT)
			{
				Supplys[i].isExist = false;
			}
		}
	}
}

void Destroy(){

	int i = 0;
	//飞机已被摧毁，但未播放完爆炸动画
	if (Plane.state >= DESTROY && Plane.state <= Plane.statemax)
	{
		drawAlpha(&Img_temp, Plane.x, Plane.y, &Img_plane_destroy[Plane.state - DESTROY]);//数组下标从0开始

		//10帧后，绘制下一状态的贴图
		if (Framer(&Plane.cnt[DESTROY], 10))
		{
			Plane.state++;
		}
	}

	for (i = 0; i < Mygame.enemynum; i++)
	{
		if (Enemys[i].state >= DESTROY && Enemys[i].state <= Enemys[i].statemax)
		{
			switch (Enemys[i].type)
			{
			case ENEMYA:
				drawAlpha(&Img_temp, Enemys[i].x, Enemys[i].y, &Img_enemya_destroy[Enemys[i].state - DESTROY]);
				break;
			case ENEMYB:
				drawAlpha(&Img_temp, Enemys[i].x, Enemys[i].y, &Img_enemyb_destroy[Enemys[i].state - DESTROY]);
				break;
			case ENEMYC:
				drawAlpha(&Img_temp, Enemys[i].x, Enemys[i].y, &Img_enemyc_destroy[Enemys[i].state - DESTROY]);
				break;
			default:
				break;
			}

			if (Framer(&Enemys[i].cnt[DESTROY], 10))
			{
				Enemys[i].state++;
			}
		}
	}//end of for

	putimage(0, 0, &Img_temp);
}

void PlaneFight(){

	int i = 0;
	int j = 0;

	for (i = 0; i < Mygame.enemynum; i++)
	{
		if (Enemys[i].state >= DESTROY)
		{
			continue;
		}
		
		for (j = 0; j < BULLETNUM; j++)
		{
			if (Bullets[j].isExist)
			{
				//判断子弹是否与敌机碰撞
				if (Bullets[j].x >= Enemys[i].x && Bullets[j].y >= Enemys[i].y
					&&Bullets[j].x <= Enemys[i].x + Enemys[i].width
					&&Bullets[j].y <= Enemys[i].y + Enemys[i].height)
				{
					Bullets[j].isExist = false;
					Enemys[i].HP--;
					
					if (Enemys[i].HP <= 0)
					{
						Enemys[i].state = DESTROY;
						//摧毁敌机加分并播放音效
						switch (Enemys[i].type)
						{
						case ENEMYA:
							PlayMusic(ENEMYA_DOWN);
							Mygame.score += 100;
							break;
						case ENEMYB:
							PlayMusic(ENEMYB_DOWN);
							Mygame.score += 300;
							break;
						case ENEMYC:
							PlayMusic(ENEMYC_DOWN);
							Mygame.score += 1000;
							break;
						default:
							break;
						}
					}
					else
					{
						Enemys[i].state = UNDERATTACK;
					}
				}
			}
		}//end of for
	}//end of for
}

void CrashPlane(){

	int i = 0;

	if (Plane.state >= DESTROY)
	{
		return;
	}

	for (i = 0; i < Mygame.enemynum; i++)
	{
		if (Enemys[i].state >= DESTROY)
		{
			continue;
		}
		if (IsCollision(Enemys[i].x, Enemys[i].y, Enemys[i].type))
		{
			Enemys[i].state = DESTROY;
			Plane.HP--;
			if (Plane.HP <= 0)
			{
				Plane.state = DESTROY;
				PlayMusic(ME_DOWN);
			}
		}
	}//end of for
}

void GetSupply(){

	int i = 0;

	for (i = 0; i < SUPPLYNUM; i++)
	{
		if (!Supplys[i].isExist)
		{
			continue;
		}
		if (IsCollision(Supplys[i].x, Supplys[i].y, Supplys[i].type))
		{
			Supplys[i].isExist = false;
			if (Supplys[i].type == BULLET_SUPPLY)
			{
				Plane.bullet_supply = clock();
				PlayMusic(GET_BULLET);
			}
			else
			{
				PlayMusic(GET_BOMB);
				if (Plane.bomb_supply < 5)
				{
					Plane.bomb_supply++;
				}
			}
		}
	}//end of for
}
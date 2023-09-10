#include "stdafx.h"
#include "DealObject.h"
#include "Tools.h"
#include "Game.h"

bool Timer(clock_t *ts, clock_t td){

	if (clock() - *ts >= td)
	{
		*ts = clock();
		return true;
	}
	else
	{
		return false;
	}
}

bool Framer(int *cnt, int fd){

	if (*cnt == (fd-1))
	{
		*cnt = 0;
		return true;
	}
	else
	{
		(*cnt)++;//易错点
		return false;
	}
}

bool IsCollision(int x, int y, int type){

	//根据类型计算出对象的所有碰撞点，再一个一个进行判断
	switch (type)
	{
	case ENEMYA:
		if (IsinTriangle(x + ENEMYAW / 2, y + ENEMYAH)
			|| IsinTriangle(x, y + ENEMYAH / 3)
			|| IsinTriangle(x + ENEMYAW, y + ENEMYAH / 3)
			|| IsinTriangle(x + ENEMYAW / 2, y))
		{
			return true;
		}
		break;
	case ENEMYB:
		if (IsinTriangle(x + ENEMYBW / 3, y + ENEMYBH)
			|| IsinTriangle(x + ENEMYBW / 3 * 2, y + ENEMYBH)
			|| IsinTriangle(x, y + ENEMYBH / 3)
			|| IsinTriangle(x, y + ENEMYBH / 3 * 2)
			|| IsinTriangle(x + ENEMYBW, y + ENEMYBH / 3)
			|| IsinTriangle(x + ENEMYBW, y + ENEMYBH / 3 * 2))
		{
			return true;
		}
		break;
	case ENEMYC:
		if (IsinTriangle(x + ENEMYCW / 3, y + ENEMYCH)
			|| IsinTriangle(x + ENEMYCW / 3 * 2, y + ENEMYCH)
			|| IsinTriangle(x, y)
			|| IsinTriangle(x + ENEMYCW, y)
			|| IsinTriangle(x, y + ENEMYCH / 3)
			|| IsinTriangle(x, y + ENEMYCH / 3 * 2)
			|| IsinTriangle(x + ENEMYCW, y + ENEMYCH / 3)
			|| IsinTriangle(x + ENEMYCW, y + ENEMYCH / 3 * 2))
		{
			return true;
		}
		break;
	case BULLET_SUPPLY:

		if (IsinTriangle(x, y)
			|| IsinTriangle(x + BULLET_SUPPLYW, y)
			|| IsinTriangle(x + BULLET_SUPPLYW, y + BULLET_SUPPLYH)
			|| IsinTriangle(x, y + BULLET_SUPPLYH)
			|| IsinTriangle(x, y + BULLET_SUPPLYH / 2)
			|| IsinTriangle(x + BULLET_SUPPLYW, y + BULLET_SUPPLYH / 2))
		{
			return true;
		}
		break;
	case BOMB_SUPPLY:
		if (IsinTriangle(x, y)
			|| IsinTriangle(x + BOMB_SUPPLYW, y)
			|| IsinTriangle(x + BOMB_SUPPLYW, y + BOMB_SUPPLYH)
			|| IsinTriangle(x, y + BOMB_SUPPLYH)
			|| IsinTriangle(x, y + BOMB_SUPPLYH / 2)
			|| IsinTriangle(x + BOMB_SUPPLYW, y + BOMB_SUPPLYH / 2))
		{
			return true;
		}
		break;
	default:
		break;
	}
	return false;
}

bool IsinTriangle(int x, int y){

	//定义6个变量记录三角形战机3个点的坐标
	int x1 = Plane.x + Plane.width / 2;
	int y1 = Plane.y;
	int x2 = Plane.x;
	int y2 = Plane.y + Plane.height;
	int x3 = Plane.x + Plane.width;
	int y3 = Plane.y + Plane.height;
	//计算这3个点构成的三角形的面积
	double s1 = 0.5 * fabs((double)((x1*y2 - x2*y1) + (x2*y3 - x3*y2) + (x3*y1 - x1*y3)));
	//计算待判断点和其中2个点构成的三角形的面积
	double s2 = 0.5 * fabs((double)((x*y2 - x2*y) + (x2*y3 - x3*y2) + (x3*y - x*y3)));
	double s3 = 0.5 * fabs((double)((x1*y - x*y1) + (x*y3 - x3*y) + (x3*y1 - x1*y3)));
	double s4 = 0.5 * fabs((double)((x1*y2 - x2*y1) + (x2*y - x*y2) + (x*y1 - x1*y)));

	if (fabs(s1 - s2 - s3 - s4) < DBL_EPSILON)
	{
		return true;
	}
	else
	{
		return false;
	}
}

void CtrlFPS(clock_t start_time){

	clock_t running_time = clock() - start_time;

	int sleep_time = 13 - running_time;
	if (sleep_time > 0)
	{
		Sleep(sleep_time);
	}

	Mygame.FPS = 1000 / (clock() - start_time);
}

void drawAlpha(IMAGE *dstimg, int x, int y, IMAGE *srcimg)
{
	// 变量初始化
	DWORD *dst = GetImageBuffer(dstimg);
	DWORD *src = GetImageBuffer(srcimg);
	int src_width = srcimg->getwidth();
	int src_height = srcimg->getheight();
	int dst_width = (dstimg == NULL ? getwidth() : dstimg->getwidth());
	int dst_height = (dstimg == NULL ? getheight() : dstimg->getheight());

	// 计算贴图的实际长宽
	int iwidth = (x + src_width > dst_width) ? dst_width - x : src_width;		// 处理超出右边界
	int iheight = (y + src_height > dst_height) ? dst_height - y : src_height;	// 处理超出下边界
	if (x < 0) { src += -x;				iwidth -= -x;	x = 0; }				// 处理超出左边界
	if (y < 0) { src += src_width * -y;	iheight -= -y;	y = 0; }				// 处理超出上边界

	// 修正贴图起始位置
	dst += dst_width * y + x;
	// 实现透明贴图
	for (int iy = 0; iy < iheight; ++iy)
	{
		for (int i = 0; i < iwidth; ++i)
		{
			int sa = ((src[i] & 0xff000000) >> 24);//获取阿尔法值
			if (sa != 0)//假如是完全透明就不处理
				if (sa == 255)//假如完全不透明则直接拷贝
					dst[i] = src[i];
				else//真正需要阿尔法混合计算的图像边界才进行混合
					dst[i] = ((((src[i] & 0xff0000) >> 16) + ((dst[i] & 0xff0000) >> 16) * (255 - sa) / 255) << 16) | ((((src[i] & 0xff00) >> 8) + ((dst[i] & 0xff00) >> 8) * (255 - sa) / 255) << 8) | ((src[i] & 0xff) + (dst[i] & 0xff) * (255 - sa) / 255);
		}
		dst += dst_width;
		src += src_width;
	}
}


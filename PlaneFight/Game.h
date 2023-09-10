#ifndef GAME_DEFINITIONS // GAME_DEFINITIONS_H
#define GAME_DEFINITIONS

enum musictype {
	GAMESTART,         /* 游戏开始音乐 */
	BULLET,            /* 子弹音效 */
	BUTTON,            /* 按钮音效 */
	ENEMYA_DOWN,       /* 敌人 A 被击落音效 */
	ENEMYB_DOWN,       /* 敌人 B 被击落音效 */
	ENEMYC_DOWN,       /* 敌人 C 被击落音效 */
	ENEMYC_FLYING,     /* 敌人 C 飞行音效 */
	GET_BULLET,        /* 获得子弹音效 */
	GET_BOMB,          /* 获得炸弹音效 */
	ME_DOWN,           /* 玩家飞机被击落音效 */
	SUPPLY,            /* 供给物品音效 */
	UPGRADE,           /* 升级音效 */
	USE_BOMB           /* 使用炸弹音效 */
};

enum button {
	NOR = 13,    /* 按钮未按下状态 */
	PRESSED,     /* 按钮按下状态 */
	PAUSE,       /* 暂停按钮 */
	RESUME,      /* 恢复按钮 */
	AGAIN,       /* 再次游戏按钮 */
	GAMEOVER     /* 游戏结束按钮 */
};

enum imgsize {
	WIDTH = 544,                  /* 游戏界面宽度 */
	HEIGHT = 793,                 /* 游戏界面高度 */
	LOGOW = 362,                  /* Logo 图片宽度 */
	LOGOH = 184,                  /* Logo 图片高度 */
	PLANEW = 82,                  /* 飞机宽度 */
	PLANEH = 101,                 /* 飞机高度 */
	ENEMYAW = 46,                 /* 敌人类型 A 宽度 */
	ENEMYAH = 34,                 /* 敌人类型 A 高度 */
	ENEMYA_DESTROYW = 46,         /* 敌人类型 A 被摧毁时宽度 */
	ENEMYA_DESTROYH = 41,         /* 敌人类型 A 被摧毁时高度 */
	ENEMYBW = 55,                 /* 敌人类型 B 宽度 */
	ENEMYBH = 79,                 /* 敌人类型 B 高度 */
	ENEMYB_DESTROYW = 55,         /* 敌人类型 B 被摧毁时宽度 */
	ENEMYB_DESTROYH = 76,         /* 敌人类型 B 被摧毁时高度 */
	ENEMYCW = 135,                /* 敌人类型 C 宽度 */
	ENEMYCH = 206,                /* 敌人类型 C 高度 */
	ENEMYC_DESTROYW = 132,        /* 敌人类型 C 被摧毁时宽度 */
	ENEMYC_DESTROYH = 209,        /* 敌人类型 C 被摧毁时高度 */
	BULLET_SUPPLYW = 46,          /* 子弹供给物品宽度 */
	BULLET_SUPPLYH = 70,          /* 子弹供给物品高度 */
	BOMB_SUPPLYW = 48,            /* 炸弹供给物品宽度 */
	BOMB_SUPPLYH = 86,            /* 炸弹供给物品高度 */
	BULLETW = 5,                  /* 子弹宽度 */
	BULLETH = 11,                 /* 子弹高度 */
	BOMBW = 50,                   /* 炸弹宽度 */
	BOMBH = 37,                   /* 炸弹高度 */
	LIFEW = 37,                   /* 生命值宽度 */
	LIFEH = 46,                   /* 生命值高度 */
	BUTTONSW = 48,                /* 按钮宽度 */
	BUTTONSH = 36,                /* 按钮高度 */
	AGAINW = 400,                 /* 再次游戏按钮宽度 */
	AGAINH = 54,                  /* 再次游戏按钮高度 */
	STARTW = 178,                 /* 游戏开始按钮宽度 */
	STARTH = 70,                  /* 游戏开始按钮高度 */
	SPACING = 5,                  /* 不同元素之间的间距 */
	TEXT1 = 64,                   /* 文本大小 1 */
	TEXT2 = 35,                   /* 文本大小 2 */
	TEXT3 = 50,                   /* 文本大小 3 */
	TEXT4 = 32,                   /* 文本大小 4 */
	TEXT5 = 24,                   /* 文本大小 5 */
	PLANESPEED = 8,               /* 飞机速度 */
	BULLETSPEED = 8,              /* 子弹速度 */
	ENEMYASPEED1 = 3,             /* 敌人类型 A 速度 1 */
	ENEMYASPEED2 = 4,             /* 敌人类型 A 速度 2 */
	ENEMYBSPEED1 = 2,             /* 敌人类型 B 速度 1 */
	ENEMYBSPEED2 = 3,             /* 敌人类型 B 速度 2 */
	ENEMYCSPEED = 1,              /* 敌人类型 C 速度 */
	SUPPLYSPEED = 2               /* 供给物品速度 */
};


typedef struct game {
	int gamelevel;    /* 游戏级别 */
	int score;        /* 得分 */
	int enemynum;     /* 敌人数量 */
	int enemyPCT1;    /* 敌人生成比例 1 */
	int enemyPCT2;    /* 敌人生成比例 2 */
	int speedPCT;     /* 速度比例 */
	int supplyPCT1;   /* 供给物品生成比例 1 */
	int supplyPCT2;   /* 供给物品生成比例 2 */
	int FPS;          /* 帧率 */
} Game;

// 游戏中使用的外部图像资源声明
extern IMAGE Img_temp;                     /* 临时图像，可能用于临时操作或传递图像数据 */
extern IMAGE Img_bk;                       /* 游戏背景图像 */
extern IMAGE Img_buttons_nor[4];           /* 普通状态的按钮图像数组，包括不同类型的按钮 */
extern IMAGE Img_buttons_pressed[2];       /* 按下状态的按钮图像数组，用于按钮按下时的效果 */
extern IMAGE Img_states[2];                /* 表示游戏状态的图像数组，例如游戏暂停时和游戏运行时的状态 */
extern IMAGE Img_bullets[2];               /* 不同类型子弹的图像数组，可能包括不同方向或类型的子弹 */
extern IMAGE Img_supplys[2];               /* 不同类型供给物品的图像数组，供给物品可能包括子弹、炸弹等 */
extern IMAGE Img_plane[2];                 /* 玩家飞机的图像数组，可能包括不同状态或方向的图像 */
extern IMAGE Img_plane_destroy[4];		   /* 玩家飞机被摧毁不同阶段的图像数组，例如爆炸效果的不同帧 */
extern IMAGE Img_enemya;                   /* 敌人类型 A 的图像 */
extern IMAGE Img_enemya_destroy[4];        /* 敌人类型 A 被摧毁不同阶段的图像数组，例如爆炸效果的不同帧 */
extern IMAGE Img_enemyb[2];                /* 敌人类型 B 的图像数组 */
extern IMAGE Img_enemyb_destroy[4];        /* 敌人类型 B 被摧毁不同阶段的图像数组，例如爆炸效果的不同帧 */
extern IMAGE Img_enemyc[3];                /* 敌人类型 C 的图像数组 */
extern IMAGE Img_enemyc_destroy[6];        /* 敌人类型 C 被摧毁不同阶段的图像数组，例如爆炸效果的不同帧 */


extern Game Mygame;				/* 游戏状态 */
extern bool ResumeBottonDown;   /* 恢复按钮按下状态 */

/**
 * @brief 加载图片资源
 */
void LoadImages();

/**
 * @brief 初始化游戏
 */
void InitGame();

/**
 * @brief 绘制游戏界面
 */
void DrawINTF();

/**
 * @brief 绘制玩家飞机
 */
void DrawPlane();

/**
 * @brief 绘制弹药
 */
void DrawAmmo();

/**
 * @brief 检查游戏级别
 */
void LevelCheck();

/**
 * @brief 显示文本信息
 */
void Textout();

/**
 * @brief 游戏开始逻辑
 */
void GameStart();

/**
 * @brief 游戏结束逻辑
 * @return 游戏结束状态
 */
int GameOver();

/**
 * @brief 暂停游戏
 */
void Pause();

/**
 * @brief 检查等级
 */
void LevelChack();

/**
 * @brief 播放音乐
 * @param type 音乐类型
 */
void PlayMusic(int type);

#endif // GAME_DEFINITIONS_H


#define ENEMYNUMAX 30
#define SUPPLYNUM 5
#define BULLETNUM 20

enum planetype{
	PLANE,
	ENEMYA,
	ENEMYB,
	ENEMYC,
};

enum supplytype{
	BULLET1 = 4,
	BULLET2,
	BULLET_SUPPLY,
	BOMB_SUPPLY
};

enum planestate{
	NORMAL1,
	NORMAL2,
	UNDERATTACK,
	DESTROY,
};

typedef struct aircraft{
	int type;//飞机类型
	int HP;//剩余血量
	int bomb_supply;//炸弹数量
	clock_t bullet_supply;//弹药补给的开始时间
	int x;
	int y;
	int height;
	int width;
	int speed;
	int state;//飞机当前的状态
	int statemax;//飞机的最大状态号
	int cnt[4];//四个计帧器
}Aircraft;

typedef struct ammo{
	int type;
	bool isExist;//是否存在
	int x;
	int y;
	int speed;
	int height;
	int width;
}Ammo;

extern Aircraft Plane;
extern Aircraft Enemys[ENEMYNUMAX];
extern Ammo Supplys[SUPPLYNUM];
extern Ammo Bullets[BULLETNUM];

void PlayerMove();
void CreatBullet();
void BulletMove();
void CreatSupply();
void SupplyMove();
void CreatEnemy();
void EnemyMove();
void Destroy();
void PlaneFight();
void CrashPlane();
void GetSupply();
void Bombing();
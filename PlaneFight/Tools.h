


void CtrlFPS(clock_t start_time);
bool Timer(clock_t *ts, clock_t td);
bool Framer(int *cnt, int fd);
bool IsCollision(int x, int y, int type);
bool IsinTriangle(int x, int y);
void drawAlpha(IMAGE *dstimg, int x, int y, IMAGE *srcimg);
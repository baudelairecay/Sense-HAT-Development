#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>



int fill(int fd, int color);
int draw(int fd, short x, short y, int color);
int drawArr(int fd, short arr[8][8]);
int clear(int fd);
int drawTriangle(int fd, int color);

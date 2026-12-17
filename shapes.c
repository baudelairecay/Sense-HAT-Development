#include "framebuffer.h"

int  drawTriangle(int fd, int color){
        short arr[8][8] = {
                          {0,0,0,0,0,0,0,0},
                          {0,0,0,0,0,0,0,0},
                          {0,0,0,0,0,0,0,0},
                          {0,0,0,0,0,0,0,0},
                          {0,0,0,0,0,0,0,0},
                          {0,0,0,0,0,0,0,0},
                          {0,0,0,0,0,0,0,0},
                          {0,0,0,0,0,0,0,0}};
        for(int i = 0; i < 8; i++){
                for(int j = 0; j < 8; j++){
                        if(i < j){
                                 arr[i][j] = color;
                        }
               }
        }
        int out = drawArr(fd, arr);
        off_t new_offset = lseek(fd,0,SEEK_SET);
        return out;
}
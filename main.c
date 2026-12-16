#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>

// Frame Buffers are blocks of memory that hold the pixel data for an image or video
// The frame buffer file I am concerned with is /dev/fb0
// this file allows access to raw video memory
// Writing: To store or send data to a memory location, storage device, file, or output device.
// File Offsets: The distance(in bytes) from where you started writing to a file


// Open function: essentially allows me to write to the frame buffer or read from it, depending on what flags I give it
// Write function: Writes up to a specified number of bytes(it may write less) from a frame buffer to an open file descriptor.
// The Write function advances the file offset by the number of bytes successfully written. Returns the number of bytes successfully written or -1.
//

int fill(int fd, int color){
        short arr[64];
        for(int i = 0; i < 64; i++){
                arr[i] = color;
        }
        int out = write(fd, arr, sizeof(short)*64); // I use short here since each pixel in the SenseHat matrix uses 2 bytes to store color.
        off_t new_offset = lseek(fd,0,SEEK_SET); // Resets file offset for future operations.
        return out;
}

int draw(int fd, short x, short y, int color){
        short arr[8][8] = {
                                                {0,0,0,0,0,0,0,0},
                                                {0,0,0,0,0,0,0,0},
                                                {0,0,0,0,0,0,0,0},
                                                {0,0,0,0,0,0,0,0},
                                                {0,0,0,0,0,0,0,0},
                                                {0,0,0,0,0,0,0,0},
                                                {0,0,0,0,0,0,0,0},
                                                {0,0,0,0,0,0,0,0}}; // it is important to initalize this array, when you don't random garbage values are generated.

        arr[x][y] = color;
        int out = write(fd, arr,sizeof(short)*64);
        off_t new_offset = lseek(fd,0, SEEK_SET);
        return out;
}

int clear(int fd){
        short arr[64];
        for(int i = 0; i < 64; i++){
                arr[i] = 0;
        }
        int out = write(fd, arr, sizeof(short)*64);
        off_t new_offset = lseek(fd, 0, SEEK_SET);
        return out;
}

void drawTriangle(int fd, int color){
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
        write(fd,arr,sizeof(short)*64);
        off_t new_offset = lseek(fd,0,SEEK_SET);
}
int main(void){
        const char* val = "/dev/fb0";
        int out = open(val, O_RDWR); // outputs 1,2, or 3 for success and -1 for failure
                int c = 0xE2B0;
                drawTriangle(out, c);
                                clear(out);
                close(out);
        return 0;
}

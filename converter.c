#include <stdio.h>
#include <stdlib.h>
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"
#include <sys/ioctl.h>
#include "asciiValues.h"

int main() {

    struct winsize terminalWindow;
    ioctl(0, TIOCGWINSZ, &terminalWindow);

    int terminalHeight = terminalWindow.ws_row;
    int terminalWidth = terminalWindow.ws_col;

    int width, height, channels;
    unsigned char *img = stbi_load("yourFileHere.jpg", &width, &height, &channels, 0);
    if(img == NULL) {
          printf("Error in loading the image\n");
          exit(1);
    }
    printf("Converted an image with a width of %dpx, a height of %dpx and %d channels\n", width, height, channels);

    float offsetX = height / terminalHeight;
    float offsetY = offsetX /2;

    FILE *pFile = fopen("asciiValues.h", "w");
    fprintf(pFile, "#ifndef ASCIIVALUES_H\n#define ASCIIVALUES_H \n \nint asciiValues[1000][1000] = {");
    for (float i = 0; i < height; i +=offsetX){
        fprintf(pFile, "{");
        for (float j = 0; j < width; j +=offsetY){
            int horizontalNum = i /offsetY;
            int verticalNum = j/offsetX;
            int index = (i * width + j) * 3;
            unsigned char r = img[index + 0];
            unsigned char g = img[index + 1];
            unsigned char b = img[index + 2];
            float brightness = (r + g + b) / 3.0f;
            if (brightness <= 50){
                brightness = 4;
            } else if (brightness > 50 && brightness <= 80){
                brightness = 3;
            } else if (brightness > 80 && brightness <= 130){
                brightness = 2;
            } else if (brightness > 130 && brightness <= 170){
                brightness = 1;
            } else if (brightness > 170){
                brightness = 0;
            }
            fprintf(pFile, "%.0f, ", brightness); 
        }
        fprintf(pFile, "},\n");
    }
    fprintf(pFile, "}; \n\n#endif");
    fclose(pFile);
    return 0;
}
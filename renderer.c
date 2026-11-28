#include <stdio.h>
#include <string.h>
#include <sys/ioctl.h>
#include "asciiValues.h"

int main(){

    struct winsize terminalWindow;
    ioctl(0, TIOCGWINSZ, &terminalWindow);
    printf("rows %d\n", terminalWindow.ws_row);
    printf("cols %d\n", terminalWindow.ws_col);

    for (int j = 0; j < terminalWindow.ws_row; j++ ){
        for (int i = 0; i < terminalWindow.ws_col; i++ ){
            if (asciiValues[j][i] == 0) {
                printf("8");
            } else if (asciiValues[j][i] == 1) {
                printf("l");
            } else if (asciiValues[j][i] == 2){
                printf(";");
            } else if (asciiValues[j][i] == 3){
                printf(".");
            } else if (asciiValues[j][i] == 4){
                printf(" ");
            } else {
                printf(" ");
            }
            
        }
    }
    return 0;
}
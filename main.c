#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include <stdint.h>
#include <unistd.h>
/*
void progress_bar(int seconds) {
    int width = 50;
    for (int i = 0; i <= width; i++) {
        printf("\r[");
        for (int j = 0; j < i; j++) printf("#");
        for (int j = i; j < width; j++) printf(" ");
        printf("] %d%% \n", (i * 100) / width);
        fflush(stdout);
        usleep((seconds * 1000000) / width);
    }
    printf("\n");
}
*/
void progress_bar(const char *label, int seconds) {
    int width = 40;
    time_t start = time(NULL);

    while (1) {
        int elapsed   = (int)(time(NULL) - start);
        if (elapsed > seconds) elapsed = seconds;
        int remaining = seconds - elapsed;
        int filled    = (elapsed * width) / seconds;

        printf("\r\x1b[K%s [", label);
        for (int j = 0; j < filled; j++) printf("#");
        for (int j = filled; j < width; j++) printf(" ");
        printf("] %d%% | %02d:%02d min left",
               (elapsed * 100) / seconds,
               remaining / 60,
               remaining % 60);
        fflush(stdout);

        if (elapsed >= seconds) break;
        sleep(1);
    }
    printf("\n");
}
int main(int argc, char *argv[]) {
    int work_time, break_time;
    if(argc == 1){
        work_time = 25 * 60; // 25 min
        break_time = 5 * 60; // 5 min
    } else if(argc == 3){
        work_time = 60 * atoi(argv[1]);
        break_time = 60 * atoi(argv[2]);
    } else{
        printf("Wrong enter \n");
        printf("Try again \n");
        return 0;
    }
    while(true){
        printf("Start of working time!: %u min \n", work_time/60);
        progress_bar("Work", work_time);
        printf("Start of break!: %u min \n", break_time/60);
        progress_bar("break", break_time/60);
    }
    return 0;
}

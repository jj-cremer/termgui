#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/ioctl.h>
#include <unistd.h>

typedef struct
{
    int x;
    int y;
} Vector2;

typedef struct
{
    Vector2 pos;
    char csaved;
} Element;

Vector2 tsize;
Vector2 cpos;

void
clearLines(int amount)
{
    for (int i = 0; i < amount; i++) {
	printf("\033[1A");
	printf("\033[2K");
    }
    fflush(stdout);
}

void
tick()
{
    usleep(100000); // 100000 is 1/10 sec
    clearLines(tsize.y);
}

void *
mainLoop(void *arg)
{
    while (1) {
	// printf("%d|%d\n", tsize.x, tsize.y);
	for (int c = 1; c < tsize.y; c++) {
	    for (int i = 0; i < tsize.x; i++) {
		if (i == cpos.x && c == cpos.y) {
		    printf("\033[7m▲\033[0m");
		} else {
		    printf("█");
		}
	    }
	    printf("\n");
	}
	tick();
    }

    return NULL;
}

int
main()
{
    struct winsize ws;
    ioctl(STDOUT_FILENO, TIOCGWINSZ, &ws);

    tsize.x = ws.ws_col;
    tsize.y = ws.ws_row;

    system("stty -icanon -echo");

    cpos = (Vector2){1, 1};

    pthread_t thread;

    pthread_create(&thread, NULL, mainLoop, NULL);

    while (1) {
	char c = getchar();
	if (c == 'j') {
	    cpos.y++;
	} else if (c == 'k') {
	    cpos.y--;
	} else if (c == 'h') {
	    cpos.x--;
	} else if (c == 'l') {
	    cpos.x++;
	}
    }

    pthread_join(thread, NULL);
    system("stty -sane");
    return 0;
}

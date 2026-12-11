/*
Author: AI
Purpose: Blocks usage when not inside FEMU image
*/

#include <glob.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void require_femu(void)
{
    glob_t g;
    char line[128];
    size_t i;

    if (glob("/sys/class/nvme/nvme*/model", 0, NULL, &g) == 0) {
        for (i = 0; i < g.gl_pathc; i++) {
            FILE *f = fopen(g.gl_pathv[i], "r");
            if (!f)
                continue;
            if (fgets(line, sizeof(line), f) && strstr(line, "FEMU")) {
                fclose(f);
                globfree(&g);
                return;
            }
            fclose(f);
        }
        globfree(&g);
    }
    fprintf(stderr, "Not inside FEMU guest\n");
    exit(1);
}
#define _CRT_SECURE_NO_WARNINGS
#define MAX_LEN 100
#include "stdio.h"
#include "stdlib.h"

void str2int(int res[], char* n, int len);
int calculate_ith_loop(int s, int n, int carry[], int last_loop);
int max(int a, int b) { 
    int i, j;
    for(i = 1; i <= a && i <= b; i++) {
        for(j = 1; j <= a && j <= b; j++) {
            if(a * i == b * j) return a * i;
        }
    }
    return a * b;
}

int main() {
    char n[MAX_LEN];
    int k;
    scanf("%s%d", n, &k);
    int loop[MAX_LEN][MAX_LEN] = { 0 };
    // means[i][j] means starting from ith and ending at jth
    int res1[MAX_LEN] = { 0 };
    int carry[MAX_LEN] = { 0 };
    int i, j;

    int len = k;
    str2int(res1, n, len);
    int ori = res1[0];

    for (i = 0; res1[0] != ori || i == 0; i++) {
        res1[0] *= ori;
        carry[0] += res1[0] / 10;
        res1[0] %= 10;
        loop[0][0]++;
    }
    res1[0] = ori;

    for (i = 0; i < len - 1; i++) {
        if(i > 0) loop[i][i] = calculate_ith_loop(i, res1[i], carry, loop[i - 1][i - 1]);
        loop[i + 1][i + 1] = calculate_ith_loop(i + 1, res1[i + 1], carry, loop[i][i]);
        loop[0][i + 1] = max(loop[0][i], loop[i + 1][i + 1]);
    }
    printf("%d\n", loop[0][len - 1]);
    return 0;
}


void str2int(int res[], char* n, int len) {
    for (int i = 0; i < len; i++) {
        res[i] = n[len - 1 - i] - '0';
    }
}

int calculate_ith_loop(int s, int n, int carry[], int last_loop) {
    int res = n;
    int loop = 0;
    int i, j;
    for (i = 0; res != n || i == 0; i++) {
        for (j = 0; j < last_loop; j++) {
            res *= n;
            carry[s] += res / 10;
            res %= 10;
        }
        loop += last_loop;
        if (res == n) {
            return loop;
        }
        else {
            res += carry[s - 1];
            carry[s] = res / 10;
            res %= 10;
        }
    }
    return loop;
}
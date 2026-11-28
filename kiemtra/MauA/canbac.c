#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Thieu tham so!\n");
        return 1;
    }

    double n = atof(argv[1]);

    if (n < 0) {
        printf("Khong the tinh can bac hai so am!\n");
        return 2;
    }

    printf("Can bac hai cua %.2f la %.2f\n", n, sqrt(n));

    return 0;
}

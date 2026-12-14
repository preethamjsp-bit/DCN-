#include <stdio.h>

int main() {
    int h[8], r[8];

    /* positions 1,2,4 are parity; 3,5,6,7 are data */
    printf("Enter 4 data bits (space separated): ");
    scanf("%d %d %d %d", &h[3], &h[5], &h[6], &h[7]);

    h[1] = h[3] ^ h[5] ^ h[7];
    h[2] = h[3] ^ h[6] ^ h[7];
    h[4] = h[5] ^ h[6] ^ h[7];

    printf("Hamming code (positions 1 to 7): ");
    for (int i = 1; i <= 7; i++)
        printf("%d ", h[i]);

    printf("\nEnter received 7 bits: ");
    for (int i = 1; i <= 7; i++)
        scanf("%d", &r[i]);

    int c1 = r[1] ^ r[3] ^ r[5] ^ r[7];
    int c2 = r[2] ^ r[3] ^ r[6] ^ r[7];
    int c4 = r[4] ^ r[5] ^ r[6] ^ r[7];
    int pos = c4 * 4 + c2 * 2 + c1;

    if (pos == 0)
        printf("No error\n");
    else {
        printf("Error at position %d\n", pos);
        r[pos] ^= 1;
        printf("Corrected code: ");
        for (int i = 1; i <= 7; i++)
            printf("%d ", r[i]);
        printf("\n");
    }
    return 0;
}

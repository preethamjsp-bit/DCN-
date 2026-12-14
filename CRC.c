
#include <stdio.h>
#include <string.h>

char gen[] = "10001000000100001";   /* x^16 + x^12 + x^5 + 1 */

/* modulo-2 division, remainder goes into rem */
void crc(char data[], char rem[]) {
    char t[200];
    strcpy(t, data);
    int len = strlen(t);

    for (int i = 0; i <= len - 17; i++)
        if (t[i] == '1')
            for (int j = 0; j < 17; j++)
                t[i + j] = (t[i + j] == gen[j]) ? '0' : '1';

    strcpy(rem, t + len - 16);
}

int main() {
    char msg[100], code[200], recv[200], rem[17];

    printf("Enter data bits: ");
    scanf("%99s", msg);

    strcpy(code, msg);
    strcat(code, "0000000000000000");
    crc(code, rem);
    printf("CRC: %s\n", rem);

    strcpy(code, msg);
    strcat(code, rem);
    printf("Transmitted codeword: %s\n", code);

    printf("Enter received codeword: ");
    scanf("%199s", recv);

    if (strlen(recv) != strlen(code)) {
        printf("Error detected (wrong length)\n");
        return 0;
    }
    crc(recv, rem);
    if (strchr(rem, '1'))
        printf("Error detected\n");
    else
        printf("No error\n");
    return 0;
}
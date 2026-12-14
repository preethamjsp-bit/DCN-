
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

int main() {
    int s, n;
    char buf[1024];
    struct sockaddr_in addr = {0};

    addr.sin_family = AF_INET;
    addr.sin_port = htons(8081);
    addr.sin_addr.s_addr = INADDR_ANY;

    s = socket(AF_INET, SOCK_DGRAM, 0);
    if (bind(s, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
        perror("bind");
        return 1;
    }
    printf("Server waiting...\n");

    n = recvfrom(s, buf, sizeof(buf) - 1, 0, NULL, NULL);
    if (n >= 0) {
        buf[n] = '\0';
        printf("Received: %s\n", buf);
    }

    close(s);
    return 0;
}
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <arpa/inet.h>

int main() {
    int s, c, fd, n;
    char name[100] = {0}, buf[1024];
    struct sockaddr_in addr = {0};

    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);
    addr.sin_addr.s_addr = INADDR_ANY;

    s = socket(AF_INET, SOCK_STREAM, 0);
    int opt = 1;
    setsockopt(s, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
    if (bind(s, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
        perror("bind");
        return 1;
    }
    listen(s, 1);
    printf("Server waiting...\n");

    c = accept(s, NULL, NULL);
    read(c, name, sizeof(name) - 1);
    printf("Requested file: %s\n", name);

    fd = open(name, O_RDONLY);
    if (fd < 0)
        write(c, "File not found\n", 15);
    else {
        while ((n = read(fd, buf, sizeof(buf))) > 0)
            write(c, buf, n);
        close(fd);
    }

    close(c);
    close(s);
    return 0;
}
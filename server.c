#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <unistd.h>
#include <sys/un.h>
#include <poll.h>

int main(void) {
    int server = socket(AF_UNIX,SOCK_SEQPACKET,0);

    char path[1024] ;
    getcwd(path,sizeof(path));

    strcat(path,"/test.sock");

    printf("%s\n",path);

    unlink(path);

    struct sockaddr_un addr;
    addr.sun_family = AF_UNIX;
    strncpy(addr.sun_path,path,sizeof(addr.sun_path));


    int res = bind(server,(const struct sockaddr *)&addr,sizeof(addr));
    if (res != 0) {
        printf("%s\n", "Failed to bind");
        return EXIT_FAILURE;
    }

    if (listen(server,1) == -1) {
        printf("%s\n", "Failed to listen");
        return EXIT_FAILURE;
    }

    struct pollfd polldata;
    polldata.fd = server;
    polldata.events = POLLIN;

    while (1) {

        if (!poll(&polldata,1,0)) {
            continue;
        }

        int client = accept( server,NULL,NULL);

        if (client == -1) {
            printf("%s\n", "Failed to accpt client");
            return EXIT_FAILURE;
        }


        char buff[128];
        int n = 0;
        while ( (n = read(client,buff,sizeof(buff)))>0) {
            buff[n] = '\0';
            printf("%s\n",buff);
        }

        close(client);
    }
    close(server);

}

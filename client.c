#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/un.h>

int main(void) {
    int client = socket(AF_UNIX,SOCK_SEQPACKET,0);

    char path[1024] ;
    getcwd(path,sizeof(path));

    strcat(path,"/test.sock");

    printf("%s\n",path);


    struct sockaddr_un addr;
    addr.sun_family = AF_UNIX;
    strncpy(addr.sun_path,path,sizeof(addr.sun_path));



    if (connect(client,(struct sockaddr *)&addr,sizeof(addr))==-1) {
        perror("Failed to connect to server");
        int err = errno;
        printf("Error code: %d\n", err);
        return EXIT_FAILURE;
    }

    char buff[128] = "Test test stet stest tse";
    if (write(client,buff,strlen(buff) )!= strlen(buff)) {
        perror("Failed to write to server");
        return EXIT_FAILURE;
    }

    close(client);


}

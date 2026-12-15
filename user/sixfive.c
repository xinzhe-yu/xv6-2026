#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
#include "kernel/fcntl.h"

/* 
Read every file
for each file
start with flag on
while flag on, accumlate if its a digit
until hit a character in set thene flag off and print the digit in buffer
*/

#define MAX_BUF_SIZE 64

void sixfive(int fd);

int 
main(int argc, char *argv[]) {
    int readfd; 
    if (argc == 1) {
        sixfive(0);
    } 
 
    for (int i = 1; i < argc; i++) {
        readfd = open(argv[i], O_RDONLY);
        if (readfd == -1) {
            printf("sixfive: cannot open %s\n", argv[i]);
            if (i != argc - 1) {
                continue;
            } else {
                return 1; 
            }
        }
        sixfive(readfd);
        close(readfd);
    }
    
    return 0;
}

void sixfive(int readfd) {
    int flag = 1; 
    char buff[MAX_BUF_SIZE];
    memset(buff, 0, sizeof(buff));
    char c;
    int len = 0; 

    char *set = " -\r\t\n./,";
    int n;

    while ((n = read(readfd, &c, 1)) > 0) {
        if (flag && c >= '0' && c <= '9') {
            buff[len++] = c;
            continue;
        } else if (strchr(set, c)) {
            // dump buffer
            if (len > 0) {
                int num = atoi(buff);
                if (num % 5 == 0 || num % 6 == 0) {
                    printf("%d\n", num);
                } 
            }
            // clear buffer 
            memset(buff, 0, sizeof(buff));
            flag = 1; 
            len = 0; 
        } else { 
            flag = 0;  
            memset(buff, 0, sizeof(buff));
            len = 0; 
        }
    }

    // dump buffer
    if (len > 0) {
        int num = atoi(buff);
        if (num % 5 == 0 || num % 6 == 0) {
            printf("%d\n", num);
        } 
    }
    // clear buffer 
    memset(buff, 0, sizeof(buff));
    flag = 1; 
    len = 0; 
}


/* 
Notes: 
flag && digit -> add to buffer
divider set -> dump buf, clear buf, flag true
none digit -> flag false, clear buf

  7\n\n30\n     30
  \n6e          none
  \nx6          none
  6x6           none
  5,,10         5 10
  2000)) 25     25
  xv6 6x /6,    6

A bit distracted 2-4 hours 

*/
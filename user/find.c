#include "kernel/types.h"
#include "user/user.h"
#include "kernel/fcntl.h"
#include "kernel/fs.h"
#include "kernel/stat.h"

void find(char* name, char* curr_dir);

int
main (int argc, char *argv[]) {

    if (argc < 3) {
        fprintf(2, "usage: <dir> <name>");
    }

    find(argv[2], argv[1]);
    return 0;

}

void find(char* name, char* curr_dir) {
    //fprintf(2, "find: %s\n", curr_dir);
    struct dirent de;
    struct stat st;
    char buf[512], *p;

    p = buf;

    memset(buf, 0, sizeof(buf));
    int fd; 

    // Open self and check self 
    if ((fd = open(curr_dir, O_RDONLY)) < 0) {
        fprintf(2, "find: cannot open %s\n", curr_dir);
        return;
    }

    if (fstat(fd, &st) < 0) {
        fprintf(2, "find: cannot stat %s\n", curr_dir);
        close(fd);
        return;
    }

    // Decide file device or dir
    switch (st.type) {
        case T_DIR:
            if (strlen(curr_dir) + 1 + DIRSIZ + 1 > sizeof buf) {
                printf("find: path too long\n");
                return; 
            }

            strcpy(buf, curr_dir);
            p = buf + strlen(buf);
            *p++ = '/';

            while (read(fd, &de, sizeof(de)) == sizeof(de)) {
                if (de.inum == 0) {
                    continue;
                }
                if (!strcmp(de.name, ".")) {
                    continue; 
                }
                if (!strcmp(de.name, "..")) {
                    continue; 
                }
                memmove(p, de.name, DIRSIZ);
                p[DIRSIZ] = 0; // Create path curr_dir/new_dir 
                if (!strcmp(name, de.name)) {
                    printf("%s/%s\n", curr_dir, name);
                }
                find(name, buf);
            }
    }
    close(fd);
}



/* 
Note: 
Given a dir and a name
Starting at the dir ->
search through all dirent for the name: file vs dir 
track file since stat needs full path 
and recurse upon folder and skip . .. 
if find print full path 



The fd opened on path has an offset that points to path's directory content which holds all
its childrens' 

fd -> offset -> 1st dirent 

strlen(path) + 1     + DIRSIZ        + 1
"./a"          "/"     name (≤14)      '\0'


struct dirent {
  ushort inum;
  char name[DIRSIZ] __attribute__((nonstring));
};


*/
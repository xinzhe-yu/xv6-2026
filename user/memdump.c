#include "kernel/types.h"
#include "user/user.h"
#include "kernel/fcntl.h"

void memdump(char *fmt, char *data, int len);

#define I_BYTE 4
#define P_BYTE 8
#define H_BYTE 2
#define C_BYTE 1
#define s_BYTE 8

int
main(int argc, char *argv[])
{
  if (argc == 1) {
    printf("Example 1:\n");
    int a[2] = {61810, 2026};
    memdump("ii", (char *)a, sizeof(a));

    printf("Example 2:\n");
    memdump("S", "a string", sizeof("a string"));

    printf("Example 3:\n");
    char *s = "another";
    memdump("s", (char *)&s, sizeof(s));

    struct sss {
      char *ptr;
      int num1;
      short num2;
      char byte;
      char bytes[8];
    } example;

    example.ptr = "hello";
    example.num1 = 1819438967;
    example.num2 = 100;
    example.byte = 'z';
    strcpy(example.bytes, "xyzzy");

    printf("Example 4:\n");
    memdump("pihcS", (char *)&example, sizeof(example));

    printf("Example 5:\n");
    memdump("sccccc", (char *)&example, sizeof(example));
  } else if (argc == 2) {
    // format in argv[1], up to 512 bytes of data from standard input.
    char data[512];
    int n = 0;
    memset(data, '\0', sizeof(data));
    while (n < sizeof(data)) {
      int nn = read(0, data + n, sizeof(data) - n);
      if (nn <= 0)
        break;
      n += nn;
    }
    memdump(argv[1], data, n);
  } else {
    printf("Usage: memdump [format]\n");
    exit(1);
  }
  exit(0);
}

void
memdump(char *fmt, char *data, int len)
{
  // Your code here.  `data` holds `len` valid bytes.
  if (len == 0) {
    return;
  }

  int data_read = 0; // bytes 
  // Format is an string, parse each c
  for (char* s = fmt; *s != '\0'; s++) {
    switch (*s) {
    case ('i'):
      if ((data_read + I_BYTE) > len) {
        fprintf(2, "memdump: not enough data for %s\n", s);
        return; 
      }
      printf("%d", *(int*)(data + data_read));
      data_read += I_BYTE;
      break; 

    case ('p'):
      if ((data_read + P_BYTE) > len) {
        fprintf(2, "memdump: not enough data for %s\n", s);
        return; 
      }
      printf("%lx", *(long*)(data + data_read));
      data_read += P_BYTE;
      break; 

    case ('h'):
      if ((data_read + H_BYTE) > len) {
        fprintf(2, "memdump: not enough data for %s\n", s);
        return; 
      }
      printf("%d", *(uint16*)(data + data_read));
      data_read += H_BYTE;
      break; 

    case ('c'):
      if ((data_read + C_BYTE) > len) {
        fprintf(2, "memdump: not enough data for %s\n", s);
        return; 
      }
      printf("%c", *(data + data_read));
      data_read += C_BYTE;
      break; 

    case ('s'):
      if ((data_read + s_BYTE) > len) {
        fprintf(2, "memdump: not enough data for %s\n", s);
        return; 
      }
      printf("%s", *(char**)(data + data_read));
      data_read += s_BYTE;
      break; 

    case ('S'):
      if ((data_read + sizeof(data)) > len) {
        fprintf(2, "memdump: not enough data for %s\n", s);
        return; 
      }
      write(1, data + data_read, len);
      data_read += len;
      break;

    default:
      break;
    }
    printf("\n");
  }

  

}

/*
Notes: 

Debug notes:

Example 3: Passes a pointer to a string

char *string = "abc";
Given a char *p = &string; 
Need to access pointer of "a" in "abc"

a => *(char**)p;

Common mistake: 
(char*)*p
this is wrong becuase p is char*, after deferencing p we hvae 1 byte of char, 
then casting a 1 byte char to char* gives us 1 byte information 


*/
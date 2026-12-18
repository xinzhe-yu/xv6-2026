what happens when argc == 1

what happens when argc == 2




print the content of the len valid bytes of memory pointed to by data in format described by the fmt argument

Cases for each item
set bytes and type
check p + byte read < len 


i: print the next 4 bytes of the data as a 32-bit integer, in decimal.
p: print the next 8 bytes of the data as a 64-bit integer, in hex.
h: print the next 2 bytes of the data as a 16-bit integer, in decimal.
c: print the next 1 byte of the data as an 8-bit ASCII character.
s: the next 8 bytes of the data contain a 64-bit pointer to a C string; print the string.
S: the rest of the data contains the bytes of a null-terminated C string; print the string.



printf("Example 1:\n");
int a[2] = {61810, 2026};
memdump("ii", (char *)a, sizeof(a));
61810
2026

  printf("Example 2:\n");
    memdump("S", "a string", sizeof("a string"));


This one is tricky, different
case (S):
    i need to restrict the bytes read to len 
    


data_read = 0

for (c : fmt) {
    switch(c):
        case(i):
            if (data_read + byte > len) {
                print not enough
            }
            
            // read 4 bytes
            printf("%i", data + offset)
            offset += 4; (offset in char)


    // read data
    if (data_read + byte > len) {
        print not enough data
    }
    data[]
}   
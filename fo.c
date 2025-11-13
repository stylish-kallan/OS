#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>

int main() {
    FILE *fp = fopen("file.txt", "w");
    if(fp==NULL) return;
    char data[]="Hello, World!";
    size_t written = fwrite(data, sizeof(char), sizeof(data)-1, fp);
    if(written != sizeof(data)-1) return;
    fclose(fp);
    fread(data, sizeof(char), 100, fp);
    return 0;
}
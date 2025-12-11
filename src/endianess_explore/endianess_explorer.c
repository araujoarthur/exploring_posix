#include <stdint.h>
#include <stdio.h>
#include <netinet/in.h>

int main(int argc, char* argv[])
{
    FILE* f = fopen("endianess.bin", "wb");
    if (!f)
    {
        perror("fopen");
        return 1;
    }

    int32_t num = 9090;
    int32_t numNetworkOrder = (int32_t) (htons((int16_t) num));
    size_t writtenElementCount = fwrite(&num, sizeof(num),1, f); 
    // note that fwrite returns the decimal count of how many elements of size N have been written. That equals to byte count only when size == 1;

    if (writtenElementCount != 1)
    {
        perror("fwrite, first");
        return 1;
    }

    writtenElementCount = fwrite(&numNetworkOrder, sizeof(numNetworkOrder), 1, f);

    if (writtenElementCount != 1)
    {
        perror("fwrite, second");
        return 1;
    }

    printf("success!\n");
    return 0;
}
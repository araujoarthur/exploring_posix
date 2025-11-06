#include <stdio.h>          // printf, sprintf
#include <stdlib.h>         // Does anyone knows why they include this?
#include <string.h>         // memcmp, memset, memcpy, etc...
#include <sys/socket.h>     // Socket functions like socket(...), bind(...), connect(...), etc...
#include <netinet/in.h>     // for the constants AF_INET, AF_INET6 and the socket address structs
#include <arpa/inet.h>      // inet_addr(...) and inet_ntoa(...)[this one is IPv4 only. For IP version agnostic it's 
                                // better to go for inet_pton/inet_ntop. Also provided here], htons(...), htonl(...), ntohs(...), ntohl(...) functions.
#include <unistd.h>         // Access to POSIX API, including the close(...) fnc

#ifdef FOR_REFERENCE_ONLY

#define	__SOCKADDR_COMMON(sa_prefix) \
  sa_family_t sa_prefix##family

#define __SOCKADDR_COMMON_SIZE	(sizeof (unsigned short int))


/* Structure describing an Internet socket address.  */
struct __attribute_struct_may_alias__ sockaddr_in
  {
    __SOCKADDR_COMMON (sin_);
    in_port_t sin_port;			/* Port number.  */
    struct in_addr sin_addr;		/* Internet address.  */

    /* Pad to size of `struct sockaddr'.  */
    unsigned char sin_zero[sizeof (struct sockaddr)
			   - __SOCKADDR_COMMON_SIZE
			   - sizeof (in_port_t)
			   - sizeof (struct in_addr)];
  };

  struct __attribute_struct_may_alias__ sockaddr
  {
    __SOCKADDR_COMMON (sa_);	/* Common data: address family and length.  */
    char sa_data[14];		/* Address data.  */
  };

#endif


typedef struct sockaddr sockaddr;
typedef struct sockaddr_in sockaddr_in;
typedef const unsigned char* BYTE_PTR;
typedef const char* BYTE_PTR_SIGNED;

/*
Uses an UNSIGNED char.
Takes a pointer to the first address of a struct, the size of the struct in bytes and prints each byte
*/
void hexdump_struct(BYTE_PTR s, size_t sz)
{
  int bytesOnLine = 0;
  for(BYTE_PTR copied = s; copied <  s+sz; copied++) {
    if (bytesOnLine >= 8) {
      printf("\n");
      bytesOnLine = 0;
    }
    printf("%x\t", *copied);
    bytesOnLine++;
  }
}

/*
Uses a SIGNED char.
Takes a pointer to the first address of a struct, the size of the struct in bytes and prints each byte
*/
void hexdump_struct_sc(BYTE_PTR_SIGNED s, size_t sz)
{
  int bytesOnLine = 0;
  for(BYTE_PTR_SIGNED copied = s; copied <  s+sz; copied++) {
    if (bytesOnLine >= 8) {
      printf("\n");
      bytesOnLine = 0;
    }
    printf("%x\t", *copied);
    bytesOnLine++;
  }
}



int main(int argc, char* argv[])
{
  sockaddr_in internetSocketAddress;
  sockaddr rawSocketAddress;

  memset(&internetSocketAddress, 0, sizeof(internetSocketAddress));
  memset(&rawSocketAddress, 0, sizeof(rawSocketAddress));

  internetSocketAddress.sin_family = AF_INET;
  internetSocketAddress.sin_port = htons(9090); // Actually, sets the $.sin_port to 33315 (0x2382 == 9090 (BE), but  in LE is 33315)
  inet_pton(AF_INET, "127.0.0.1", &internetSocketAddress.sin_addr);

  rawSocketAddress.sa_family = AF_INET;

  rawSocketAddress.sa_data[0] = 0x23;
  rawSocketAddress.sa_data[1] = 0x82;

  rawSocketAddress.sa_data[2] = 0x7F;
  rawSocketAddress.sa_data[3] = 0x0;
  rawSocketAddress.sa_data[4] = 0x0;
  rawSocketAddress.sa_data[5] = 0x1;

  int res = memcmp(&rawSocketAddress, &internetSocketAddress, sizeof(rawSocketAddress));
  printf("Result of memcmp: %d\n", res);

  hexdump_struct((BYTE_PTR)&internetSocketAddress, sizeof(internetSocketAddress));
  return 0;
}
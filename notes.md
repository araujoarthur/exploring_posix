# Notes

Notes I took while implementing. Can also include some discussions...

# `socket_structs_abi.c`
This example shows that in memory.

It's interesting test with both functions (for signed and unsigned char) to watch what happens with the integer promotion when dereferencing.

# `endianess_explorer.c`
Use `hexdump -C <file>` to see the numbers written to the file. 
The first integer (4 bytes) is in the system's byte order (BE or LE. Depends). The second is in network's byte order (BE).

0x00002382 means BE, 0x82230000 means LE.
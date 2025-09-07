#ifndef PARSE_H
#define PARSE_H
#include "structs_decl.h"

DNSMessage packet_parser(char *packet, int size);
unsigned short to_unsigned_short(char c1, char c2);

#endif
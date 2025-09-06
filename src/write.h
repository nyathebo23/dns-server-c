#ifndef WRITE_H
#define WRITE_H
#include "structs_decl.h"

DataBuffer packet_writer(DNSMessage msg);
str encode_domain_name(str domain_name);

#endif
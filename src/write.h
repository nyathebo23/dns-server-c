#ifndef WRITE_H
#define WRITE_H
#include "structs_decl.h"

DataBuffer questions_buffer(Question* question_sect, int count);
DataBuffer records_buffer(Record* record_sect, int count);
char* header_buffer(Header header_section);
DataBuffer packet_writer(DNSMessage msg);
str encode_domain_name(str domain_name);
unsigned short dualchar_to_unsigned_short(DualChar c);
void set_ushort_on_buffer(size_t* offset, char* buffer, DualChar data);
void set_uint_on_buffer(size_t* offset, char* buffer, unsigned int data);

#endif
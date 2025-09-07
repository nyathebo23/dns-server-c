#ifndef WRITE_H
#define WRITE_H
#include "structs_decl.h"

DataBuffer questions_buffer(Question* question_sect, int count);
DataBuffer records_buffer(Record* record_sect, int count);
char* header_buffer(Header header_section);
DataBuffer packet_writer(DNSMessage msg);
str encode_domain_name(str domain_name);
void set_buffer_data(size_t* offset, size_t size, char* buffer, char* data);

#endif
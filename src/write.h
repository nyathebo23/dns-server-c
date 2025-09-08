#ifndef WRITE_H
#define WRITE_H
#include "structs_decl.h"

data_buffer_t questions_buffer(question_t* question_sect, int count);
data_buffer_t records_buffer(record_t* record_sect, int count);
byte* header_buffer(header_t header_section);
data_buffer_t packet_writer(DNSMessage msg);
str encode_domain_name(str domain_name);
unsigned short dual_byte_to_unsigned_short(dual_byte c);
void set_ushort_on_buffer(size_t* offset, byte* buffer, dual_byte data);
void set_uint_on_buffer(size_t* offset, byte* buffer, unsigned int data);

#endif
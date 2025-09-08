#ifndef PARSE_H
#define PARSE_H
#include "structs_decl.h"


header_t headersection_from_buffer(byte* packet);
void set_question_in_section(question_t* section, int* index, char** qst_labels, size_t labels_size, dual_byte qclass);
void parse_question_section(int start_offset, question_t* qst_section, byte *packet, int size);
DNSMessage packet_parser(byte *packet, int size);
unsigned short to_unsigned_short(byte c1, byte c2);

#endif
#ifndef PARSE_H
#define PARSE_H
#include "structs_decl.h"


unsigned short to_unsigned_short(char c1, char c2);
Header headersection_from_buffer(char* packet);
void set_question_in_section(Question* section, int* index, char** qst_labels, size_t labels_size, unsigned short qclass);
void parse_question_section(int start_offset, Question* qst_section, char *packet, int size);
DNSMessage packet_parser(char *packet, int size);

#endif
#include <string.h> 
#include <stdlib.h>
#include "parse.h"
#include <stdio.h>

const DualChar dual_char_null = {.high_char = 0, .low_char = 0};

DNSMessage packet_parser(char *packet, int size) {
    Header header_sect = headersection_from_buffer(packet);
    if (size == 12) {
        DNSMessage msg = {
            .header = header_sect
        };
        return msg;
    }
    size_t qstcount = to_unsigned_short(packet[4], packet[5]);
    Question* question_sect = (Question*) malloc(qstcount * sizeof(Question));
    parse_question_section(12, question_sect, packet, size);
    
    Record* answer_sect = (Record*) malloc(qstcount* sizeof(Record));
    char ip[4] = {'8', '8', '8', '8'};

    for (int i = 0; i < qstcount; i++) {
        Record rec = {
            .rname = question_sect[i].qname,
            .rclass = {.high_char = 0, .low_char = 1},
            .rtype = {.high_char = 0, .low_char = 1},
            .length = {.high_char = 0, .low_char = 4},
            .ttl = 60,
            .data = ip
        };
        answer_sect[i] = rec;
    }
    DNSMessage msg = {
        .answer_section = answer_sect,
        .question_section = question_sect,
        .header = header_sect,
    };
    return msg;
}

Header headersection_from_buffer(char* packet) {
    char opcode = (packet[2] << 1) >> 4;
    bool rd = packet[2] % 2;
    char rcode = opcode == 0 ? 0 : 4;

    DualChar qstcount = {.high_char = packet[4], .low_char = packet[5]};

    Header header_sect = {
        .id = {.high_char = packet[0], .low_char = packet[1]},
        .qr = true, .opcode = opcode,
        .aa = false, .tc = false, .rd = rd, .ra = 0, .z = 0,
        .rcode = rcode,
        .qdcount = qstcount,
        .ancount = qstcount,
        .arcount = dual_char_null,
        .nscount = dual_char_null
    };
    return header_sect;
}

void parse_question_section(int start_offset, Question* qst_section, char *packet, int size) {
    int ind = start_offset;
    char* qst_labels = NULL;
    size_t new_qst_size = 0;
    int qst_num = 0;
    while (ind < size)
    {   
        if ((packet[ind] >> 6) == 3 ) {
            unsigned short offset = to_unsigned_short(((packet[ind] << 2) >> 2), packet[ind+1]);
            ind += 6;
            size_t qnamelen = strlen(packet + offset);
            qst_labels = (char*)realloc(qst_labels, new_qst_size + qnamelen);
            memcpy(qst_labels + new_qst_size, packet + offset, qnamelen);
            unsigned short qclass = to_unsigned_short(packet[ind-2], packet[ind-1]);
            set_question_in_section(qst_section, &qst_num, &qst_labels, new_qst_size + qnamelen, qclass);
            new_qst_size = 0;
        }
        else {
            size_t labelsize = packet[ind];
            if (labelsize == 0) {
                ind += 5;
                unsigned short qclass = to_unsigned_short(packet[ind-2], packet[ind-1]);
                set_question_in_section(qst_section, &qst_num, &qst_labels, new_qst_size, qclass);
                new_qst_size = 0;
                continue;
            }
            labelsize += 1;
            // printf("ind %d newqstsize %d labsize %d \n", ind, new_qst_size, labelsize);
            qst_labels = (char*)realloc(qst_labels, new_qst_size + labelsize);
            memcpy(qst_labels + new_qst_size, packet + ind, labelsize);
            new_qst_size += labelsize;
            ind += labelsize;
        }
    }
}

void set_question_in_section(Question* section, int* index, char** qst_labels, 
    size_t labels_size, unsigned short qclass) {
    str qname_str = {
        .value = *qst_labels,
        .length = labels_size
    };
    Question q = {
        .qname = qname_str,
        .qtype = {.high_char = 0, .low_char = 1},
        .qclass = qclass
    };
    section[*index] = q;
    *qst_labels = NULL;
    *index += 1;
}

unsigned short to_unsigned_short(char c1, char c2) {
    return ((unsigned short)(unsigned char)c1 << 8) | (unsigned char)c2;
}

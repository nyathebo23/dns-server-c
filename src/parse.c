#include <string.h> 
#include <stdlib.h>
#include "parse.h"

DNSMessage packet_parser(char *packet, int size) {
    char opcode = (packet[2] << 1) >> 4;
    bool rd = packet[2] % 2;
    char rcode = opcode == 0 ? 0 : 4;
    unsigned short qst_count = to_unsigned_short(packet[4], packet[5]);
    Header header_sect = {
        .id = to_unsigned_short(packet[0], packet[1]),
        .qr = true,
        .opcode = opcode,
        .aa = false,
        .tc = false,
        .rd = rd,
        .ra = 0,
        .z = 0,
        .rcode = rcode,
        .qdcount = qst_count,
        .ancount = qst_count,
        .arcount = 0,
        .nscount = 0
    };
    if (size == 12) {
        DNSMessage msg = {
            .header = header_sect,
            .answer_section = NULL,
            .question_section = NULL,
            .additionnal_section = NULL,
            .authority_section = NULL,
        };
        return msg;
    }

    size_t qname_len = strlen(packet + 12);
    char* qname1 = (char*) malloc(qname_len);
    memcpy(qname1, packet + 12, qname_len);
    str qname_str1 = {
        .value = qname1,
        .length = qname_len
    };

    Question* question_sect = (Question*) malloc(qst_count * sizeof(Question));
    Question q0 = {
        .qname = qname1,
        .qtype = 1,
        .qclass = 1
    };
    question_sect[0] = q0;
    parse_question_section(qname_len + 17, question_sect, packet, size);
    
    Record* answer_sect = (Record*) malloc(qst_count * sizeof(Record));
    char ip[4] = {'8', '8', '8', '8'};
    for (int i = 0; i < qst_count; i++) {
        Record rec = {
            .rname = question_sect[i].qname,
            .rclass = 1,
            .rtype = 1,
            .length = 4,
            .ttl = 60,
            .data = ip
        };
        answer_sect[i] = rec;
    }
    DNSMessage msg = {
        .answer_section = answer_sect,
        .question_section = question_sect,
        .additionnal_section = NULL,
        .authority_section = NULL,
        .header = header_sect,
    };
    return msg;
}

void parse_question_section(int start_offset, Question* qst_section, char *packet, int size) {
    int ind = start_offset;
    char* qst_labels;
    int new_qst_size = 0;
    int qst_num = 1;
    while (ind < size)
    {
        if ((packet[ind] >> 6) == 3 ) {
            unsigned short offset = to_unsigned_short(((packet[ind] << 2) >> 2), packet[ind+1]);
            ind += 6;
            size_t qnamelen = strlen(packet + offset);
            qst_labels = (char*)realloc(qst_labels, new_qst_size + qnamelen);
            memcpy(qst_labels + new_qst_size, packet + offset, qnamelen);
            set_question_in_section(qst_section, &qst_num, &qst_labels, new_qst_size + qnamelen);
            new_qst_size = 0;
        }
        else {
            size_t labelsize = packet[ind];
            if (labelsize == 0) {
                ind += 5;
                set_question_in_section(qst_section, &qst_num, &qst_labels, new_qst_size);
                new_qst_size = 0;
                continue;
            }
            labelsize += 1;
            qst_labels = (char*)realloc(qst_labels, new_qst_size + labelsize);
            memcpy(qst_labels + new_qst_size, packet + ind, labelsize);
            new_qst_size += labelsize;
            ind += labelsize + 4;
        }
    }
}

void set_question_in_section(Question* section, int* index, char** qst_labels, int labels_size) {
    str qname_str = {
        .value = *qst_labels,
        .length = labels_size
    };
    Question q = {
        .qname = qname_str,
        .qtype = 1,
        .qclass = 1
    };
    section[*index] = q;
    *qst_labels = NULL;
    *index += 1;
}


unsigned short to_unsigned_short(char c1, char c2) {
    return (unsigned short)(c2 << 8) | c1;
}
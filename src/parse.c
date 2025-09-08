#include <string.h> 
#include <stdlib.h>
#include "parse.h"
#include <stdio.h>

DNSMessage packet_parser(char *packet, int size) {
    unsigned short id = to_unsigned_short(packet[0], packet[1]);
    unsigned short qst_count = to_unsigned_short(packet[4], packet[5]);
    char opcode = (packet[2] << 1) >> 4;
    bool rd = packet[2] % 2;
    char rcode = opcode == 0 ? 0 : 4;
    Header header_sect = {
        .id = id,
        .qr = true, .opcode = opcode,
        .aa = false, .tc = false, .rd = rd, .ra = 0, .z = 0,
        .rcode = rcode,
        .qdcount = qst_count,
        .ancount = qst_count,
        .arcount = 0,
        .nscount = 0
    };
    if (size == 12) {
        DNSMessage msg = {
            .header = header_sect
        };
        return msg;
    }
    
    Question* question_sect = (Question*) malloc(qst_count * sizeof(Question));
    size_t qname_len = strlen(packet + 12);
    char* qname1 = (char*) malloc(qname_len);
    memcpy(qname1, packet + 12, qname_len);
    int ind = 0;
    set_question_in_section(question_sect, &ind, &qname1, qname_len);
 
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
        .header = header_sect,
    };
    return msg;
}

void parse_question_section(int start_offset, Question* qst_section, char *packet, int size) {
    int ind = start_offset;
    char* qst_labels;
    size_t new_qst_size = 0;
    int qst_num = 1;
    while (ind < size)
    {   
        printf("ind %d newqstsize %d ", ind, new_qst_size);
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

void set_question_in_section(Question* section, int* index, char** qst_labels, size_t labels_size) {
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
    unsigned short val = c1;
    val <<= 8;
    val |= c2; 
    return val;
}
#include <string.h> 
#include <stdlib.h>
#include "parse.h"
#include <stdio.h>

const dual_byte dual_byte_null = {.high_byte = 0, .low_byte = 0};

DNSMessage packet_parser(byte *packet, int size) {
    header_t header_sect = headersection_from_buffer(packet);
    if (size == 12) {
        DNSMessage msg = {
            .header = header_sect
        };
        return msg;
    }
    size_t qstcount = to_unsigned_short(packet[4], packet[5]);
    question_t* question_sect = (question_t*) malloc(qstcount * sizeof(question_t));
    parse_question_section(12, question_sect, packet, size);
    
    record_t* answer_sect = (record_t*) malloc(qstcount* sizeof(record_t));
    byte ip[4] = {8, 8, 8, 8};

    for (int i = 0; i < qstcount; i++) {
        record_t rec = {
            .rname = question_sect[i].qname,
            .rclass = {.high_byte = 0, .low_byte = 1},
            .rtype = {.high_byte = 0, .low_byte = 1},
            .length = {.high_byte = 0, .low_byte = 4},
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

header_t headersection_from_buffer(byte* packet) {
    byte opcode = (packet[2] << 1) >> 4;
    bool rd = packet[2] % 2;
    byte rcode = opcode == 0 ? 0 : 4;

    dual_byte qstcount = {.high_byte = packet[4], .low_byte = packet[5]};

    header_t header_sect = {
        .id = {.high_byte = packet[0], .low_byte = packet[1]},
        .qr = true, .opcode = opcode,
        .aa = false, .tc = false, .rd = rd, .ra = 0, .z = 0,
        .rcode = rcode,
        .qdcount = qstcount,
        .ancount = qstcount,
        .arcount = dual_byte_null,
        .nscount = dual_byte_null
    };
    return header_sect;
}

void parse_question_section(int start_offset, question_t* qst_section, byte *packet, int size) {
    int ind = start_offset;
    char* qst_labels = NULL;
    size_t new_qst_size = 0;
    int qst_num = 0;
    while (ind < size)
    {   
        if ((packet[ind] >> 6) == 3 ) {
            
            unsigned short offset = to_unsigned_short(((packet[ind] << 2) >> 2), packet[ind+1]);
            printf("hih %d\n", offset);
            ind += 6;
            size_t qnamelen = strlen(packet + offset);
            qst_labels = (char*)realloc(qst_labels, new_qst_size + qnamelen);
            memcpy(qst_labels + new_qst_size, packet + offset, qnamelen);
            dual_byte qclass = {.high_byte = packet[ind-2], .low_byte = packet[ind-1]};
            set_question_in_section(qst_section, &qst_num, &qst_labels, new_qst_size + qnamelen, qclass);
            new_qst_size = 0;
        }
        else {
            size_t labelsize = packet[ind];
            if (labelsize == 0) {
                ind += 5;
                dual_byte qclass = {.high_byte = packet[ind-2], .low_byte = packet[ind-1]};
                set_question_in_section(qst_section, &qst_num, &qst_labels, new_qst_size, qclass);
                new_qst_size = 0;
                continue;
            }
            labelsize += 1;
            if (qst_num > 0) printf("ind %d newqstsize %d labsize %d \n", ind, new_qst_size, labelsize);
            qst_labels = (char*)realloc(qst_labels, new_qst_size + labelsize);
            memcpy(qst_labels + new_qst_size, packet + ind, labelsize);
            new_qst_size += labelsize;
            ind += labelsize;
        }
    }
}

void set_question_in_section(question_t* section, int* index, char** qst_labels, 
    size_t labels_size, dual_byte qclass) {
    str qname_str = {
        .value = *qst_labels,
        .length = labels_size
    };
    question_t q = {
        .qname = qname_str,
        .qtype = {.high_byte = 0, .low_byte = 1},
        .qclass = qclass
    };
    section[*index] = q;
    *qst_labels = NULL;
    *index += 1;
}

unsigned short to_unsigned_short(byte c1, byte c2) {
    return ((unsigned short)c1 << 8) | c2;
}

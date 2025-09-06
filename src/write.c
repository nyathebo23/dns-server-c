#include "structs_decl.h"
#include <string.h> 
#include <stdlib.h>
#include "write.h"
#include <stdio.h>

DataBuffer packet_writer(DNSMessage msg) {
    Header header_section = msg.header;
    int qst_count = header_section.qdcount;
    int answer_count = header_section.ancount;

    DataBuffer qst_buff = questions_buffer(msg.question_section, qst_count);
    DataBuffer ans_buff = records_buffer(msg.answer_section, answer_count);
    char* header_buff = header_buffer(header_section);
    char* response = (char*) malloc(12 + qst_buff.size + ans_buff.size);
    memcpy(response, header_buff, 12);
    memcpy(response + 12, qst_buff.buffer, qst_buff.size);
    memcpy(response + 12 + qst_buff.size, ans_buff.buffer, ans_buff.size);
    DataBuffer buff = {
        .buffer = response,
        .size = 12 + qst_buff.size + ans_buff.size     
    };

    return buff;
}

char* header_buffer(Header header_section) {
    char* header_data = (char*) malloc(12 * sizeof(char));
    memcpy(header_data, reverse((char*)&header_section.id, 2), 2);
    char third_byte = ((char)header_section.qr << 7) | (header_section.opcode << 3) 
    | ((char)header_section.aa << 2) | ((char)header_section.tc << 1) | (char)header_section.rd;
    char fourth_byte = ((char)header_section.ra << 7) | (header_section.z << 4) | header_section.rcode;
    header_data[2] = third_byte;

    header_data[3] = fourth_byte;
    memcpy(header_data + 4, reverse((char*)&header_section.qdcount, 2), 2);
    memcpy(header_data + 6, reverse((char*)&header_section.ancount, 2), 2);
    memcpy(header_data + 8, reverse((char*)&header_section.nscount, 2), 2);
    memcpy(header_data + 10, reverse((char*)&header_section.arcount, 2), 2);

    return header_data;
}

DataBuffer questions_buffer(Question* question_sect, int count) {
    size_t qst_sect_size = 0;
    for (int i = 0; i < count; i++) {
        qst_sect_size += question_sect[i].qname.length + 5;
    }

    char *buffer = (char*) malloc(qst_sect_size);
    int offset = 0;
    for (int i = 0; i < count; i++) {
        Question question = question_sect[i];
        offset += question.qname.length;
        memcpy(buffer, question.qname.value, offset);
        buffer[offset] = 0;
        offset += 1;
        memcpy(buffer + offset, reverse((char*)&question.qtype, 2), 2);
        memcpy(buffer + offset + 2, reverse((char*)&question.qclass, 2), 2);
    }
    DataBuffer buff = {
        .buffer = buffer,
        .size = qst_sect_size     
    };
    return buff;
} 

DataBuffer records_buffer(Record* record_sect, int count) {
    size_t rec_sect_size = 0;
    for (int i = 0; i < count; i++) {
        rec_sect_size += record_sect[i].rname.length + 15;
    }

    char *buffer = (char*) malloc(rec_sect_size);
    int offset = 0;
    for (int i = 0; i < count; i++) {
        Record record = record_sect[i];
        offset += record.rname.length;
        memcpy(buffer, record.rname.value, offset);
        buffer[offset] = 0;
        offset += 1;
        memcpy(buffer + offset, reverse((char*)&record.rtype, 2), sizeof(record.rtype));
        memcpy(buffer + offset + 2, reverse((char*)&record.rclass, 2), sizeof(record.rclass));
        memcpy(buffer + offset + 4, reverse((char*)&record.ttl, 4), sizeof(record.ttl));
        memcpy(buffer + offset + 8, reverse((char*)&record.length, 2), sizeof(record.length));
        memcpy(buffer + offset + 10, reverse((char*)&record.data, 4), sizeof(record.data));
    }
    DataBuffer buff = {
        .buffer = buffer,
        .size = rec_sect_size     
    };
    return buff;
}

str encode_domain_name(str domain_name) {
    int start_index = 0;;
    char *enc =(char*) malloc((domain_name.length + 2));
    while (1)
    {
        int label_size = 0;
        char* label = "";
        int i = start_index;
        start_index += 1;
        while (i < domain_name.length && domain_name.value[i] != '.')
        {
            enc[i+1] = domain_name.value[i];
            label_size += 1;
            i += 1;
        }
        enc[start_index - 1] = (char)label_size;
        if (i >= domain_name.length) break;    
        start_index = i + 1;
    }
    enc[domain_name.length + 1] = 0;
    str enc_str = {
        .length = domain_name.length + 1,
        .value = enc
    };
    return enc_str;
}

char* reverse(char* str, int size) {
    int i, j;
    char temp;
    for (i = 0, j = size - 1; i < j; i++, j--) {
        temp = str[i];
        str[i] = str[j];
        str[j] = temp;
    }
    return str;
}

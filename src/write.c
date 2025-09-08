#include <string.h> 
#include <stdlib.h>
#include "write.h"
#include <stdio.h>

DataBuffer packet_writer(DNSMessage msg) {
    Header header_section = msg.header;
    int qst_count = dualchar_to_unsigned_short(header_section.qdcount);
    int answer_count = dualchar_to_unsigned_short(header_section.ancount);

    DataBuffer qst_buff = questions_buffer(msg.question_section, qst_count);
    DataBuffer ans_buff = records_buffer(msg.answer_section, answer_count);
    char* header_buff = header_buffer(header_section);
    size_t packet_size = 12 + qst_buff.size + ans_buff.size;
    char* response = (char*) malloc(packet_size);
    memcpy(response, header_buff, 12);
    memcpy(response + 12, qst_buff.buffer, qst_buff.size);
    memcpy(response + 12 + qst_buff.size, ans_buff.buffer, ans_buff.size);
    DataBuffer buff = {
        .buffer = response,
        .size = packet_size     
    };
    free(header_buff);
    free(qst_buff.buffer);
    free(ans_buff.buffer);
    return buff;
}

char* header_buffer(Header header_section) {
    char* header_data = (char*) malloc(12 * sizeof(char));
    size_t offset = 0;
    header_data[offset] = header_section.id.high_char;
    header_data[offset+1] = header_section.id.low_char;
    offset += 2;
    char third_byte = ((char)header_section.qr << 7) | (header_section.opcode << 3) 
    | ((char)header_section.aa << 2) | ((char)header_section.tc << 1) | (char)header_section.rd;
    char fourth_byte = ((char)header_section.ra << 7) | (header_section.z << 4) | header_section.rcode;
    header_data[2] = third_byte;
    header_data[3] = fourth_byte;
    offset += 2;

    set_ushort_on_buffer(&offset, header_data, header_section.qdcount);    
    set_ushort_on_buffer(&offset, header_data, header_section.ancount);    
    set_ushort_on_buffer(&offset, header_data, header_section.nscount);    
    set_ushort_on_buffer(&offset, header_data, header_section.arcount);    
    return header_data;
}

DataBuffer questions_buffer(Question* question_sect, int count) {
    size_t qst_sect_size = 0;
    for (int i = 0; i < count; i++) {
        qst_sect_size += question_sect[i].qname.length + 5;
    }
    char *buffer = (char*) malloc(qst_sect_size);
    size_t offset = 0;
    for (int i = 0; i < count; i++) {
        Question question = question_sect[i];
        memcpy(buffer + offset, question.qname.value, question.qname.length);
        offset += question.qname.length;
        buffer[offset] = 0;
        offset += 1;
        set_ushort_on_buffer(&offset, buffer, question.qtype);
        set_ushort_on_buffer(&offset, buffer, question.qclass);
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
    size_t offset = 0;
    for (int i = 0; i < count; i++) {
        Record record = record_sect[i];
        memcpy(buffer + offset, record.rname.value, record.rname.length);
        offset += record.rname.length;
        buffer[offset] = 0;
        offset += 1;
        set_ushort_on_buffer(&offset, buffer, record.rtype);
        set_ushort_on_buffer(&offset, buffer, record.rclass);
        set_uint_on_buffer(&offset, buffer, record.ttl);
        set_ushort_on_buffer(&offset, buffer, record.length);
        memcpy(buffer + offset, record.data, 4);
        offset += 4;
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

unsigned short dualchar_to_unsigned_short(DualChar c) {
    return ((unsigned short)(unsigned char)c.high_char << 8) | (unsigned char)c.low_char;
}

void set_ushort_on_buffer(size_t* offset, char* buffer, DualChar data) {
    buffer[*offset] = data.high_char;
    buffer[*offset + 1] = data.low_char;
    *offset += 2;
}

void set_uint_on_buffer(size_t* offset, char* buffer, unsigned int data) {
    char byte_array[4]; 
    for (size_t i = 0; i < 4; i++) {
        byte_array[i] = (char)((data >> (i * 8)) & 0xFF);
    }
    memcpy(buffer + *offset, byte_array, 4);
    *offset += 4;
};
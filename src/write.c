#include <string.h> 
#include <stdlib.h>
#include "write.h"
#include <stdio.h>

data_buffer_t packet_writer(DNSMessage msg) {
    header_t header_section = msg.header;
    int qst_count = dual_byte_to_unsigned_short(header_section.qdcount);
    int answer_count = dual_byte_to_unsigned_short(header_section.ancount);

    data_buffer_t qst_buff = questions_buffer(msg.question_section, qst_count);
    data_buffer_t ans_buff = records_buffer(msg.answer_section, answer_count);
    byte* header_buff = header_buffer(header_section);
    size_t packet_size = 12 + qst_buff.size + ans_buff.size;
    byte* response = (byte*) malloc(packet_size);
    memcpy(response, header_buff, 12);
    memcpy(response + 12, qst_buff.buffer, qst_buff.size);
    memcpy(response + 12 + qst_buff.size, ans_buff.buffer, ans_buff.size);
    data_buffer_t buff = {
        .buffer = response,
        .size = packet_size     
    };
    free(header_buff);
    free(qst_buff.buffer);
    free(ans_buff.buffer);
    return buff;
}

byte* header_buffer(header_t header_section) {
    byte* header_data = (byte*) malloc(12 * sizeof(byte));
    size_t offset = 0;
    header_data[offset] = header_section.id.high_byte;
    header_data[offset+1] = header_section.id.low_byte;
    offset += 2;
    byte third_byte = ((byte)header_section.qr << 7) | (header_section.opcode << 3) 
    | ((byte)header_section.aa << 2) | ((byte)header_section.tc << 1) | (byte)header_section.rd;
    byte fourth_byte = ((byte)header_section.ra << 7) | (header_section.z << 4) | header_section.rcode;
    header_data[2] = third_byte;
    header_data[3] = fourth_byte;
    offset += 2;

    set_ushort_on_buffer(&offset, header_data, header_section.qdcount);    
    set_ushort_on_buffer(&offset, header_data, header_section.ancount);    
    set_ushort_on_buffer(&offset, header_data, header_section.nscount);    
    set_ushort_on_buffer(&offset, header_data, header_section.arcount);    
    return header_data;
}

data_buffer_t questions_buffer(question_t* question_sect, int count) {
    size_t qst_sect_size = 0;
    for (int i = 0; i < count; i++) {
        qst_sect_size += question_sect[i].qname.length + 5;
    }
    byte *buffer = (byte*) malloc(qst_sect_size);
    size_t offset = 0;
    for (int i = 0; i < count; i++) {
        question_t question = question_sect[i];
        memcpy(buffer + offset, question.qname.value, question.qname.length);
        offset += question.qname.length;
        buffer[offset] = 0;
        offset += 1;
        set_ushort_on_buffer(&offset, buffer, question.qtype);
        set_ushort_on_buffer(&offset, buffer, question.qclass);
    }
    data_buffer_t buff = {
        .buffer = buffer,
        .size = qst_sect_size     
    };
    return buff;
} 

data_buffer_t records_buffer(record_t* record_sect, int count) {
    size_t rec_sect_size = 0;
    for (int i = 0; i < count; i++) {
        rec_sect_size += record_sect[i].rname.length + 15;
    }
    byte *buffer = (byte*) malloc(rec_sect_size);
    size_t offset = 0;
    for (int i = 0; i < count; i++) {
        record_t record = record_sect[i];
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
    data_buffer_t buff = {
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

unsigned short dual_byte_to_unsigned_short(dual_byte c) {
    return ((unsigned short)c.high_byte << 8) | c.low_byte;
}

void set_ushort_on_buffer(size_t* offset, byte* buffer, dual_byte data) {
    buffer[*offset] = data.high_byte;
    buffer[*offset + 1] = data.low_byte;
    *offset += 2;
}

void set_uint_on_buffer(size_t* offset, byte* buffer, unsigned int data) {
    byte byte_array[4]; 
    for (size_t i = 0; i < 4; i++) {
        byte_array[i] = (byte)((data >> (i * 8)) & 0xFF);
    }
    memcpy(buffer + *offset, byte_array, 4);
    *offset += 4;
};
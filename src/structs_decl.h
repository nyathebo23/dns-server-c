#ifndef STRUCTS_DECL_H
#define STRUCTS_DECL_H

#include <stdbool.h>
#include <stddef.h>

typedef unsigned char byte;

typedef struct dual_byte {
    byte high_byte;
    byte low_byte;
} dual_byte;

typedef struct header_t {
    dual_byte id;
    bool qr;
    byte opcode;
    bool aa;    
    bool tc;
    bool rd;    
    bool ra;
    byte z;
    byte rcode;    
    dual_byte qdcount;
    dual_byte ancount;
    dual_byte nscount;
    dual_byte arcount;
} header_t;

typedef struct str {
    char* value;
    size_t length;
} str;

typedef struct question_t {
    str qname;
    dual_byte qtype;
    dual_byte qclass;
} question_t;

typedef struct record_t
{
    str rname;
    dual_byte rtype;
    dual_byte rclass;
    unsigned int ttl;
    dual_byte length;
    byte* data;
} record_t;

typedef struct data_buffer_t {
    byte* buffer;
    size_t size;
} data_buffer_t;


typedef struct DNSMessage
{
    header_t header;
    question_t* question_section;
    record_t* answer_section;
    record_t* authority_section;
    record_t* additionnal_section;
} DNSMessage;


#endif
#ifndef STRUCTS_DECL_H
#define STRUCTS_DECL_H

#include <stdbool.h>
#include <stddef.h>

typedef struct DualChar {
    char high_char;
    char low_char;
} DualChar;

typedef struct Header {
    DualChar id;
    bool qr;
    char opcode;
    bool aa;    
    bool tc;
    bool rd;    
    bool ra;
    char z;
    char rcode;    
    DualChar qdcount;
    DualChar ancount;
    DualChar nscount;
    DualChar arcount;
} Header;

typedef struct str {
    char* value;
    size_t length;
} str;

typedef struct Question {
    str qname;
    DualChar qtype;
    DualChar qclass;
} Question;

typedef struct Record
{
    str rname;
    DualChar rtype;
    DualChar rclass;
    unsigned int ttl;
    DualChar length;
    char* data;
} Record;

typedef struct DataBuffer {
    char* buffer;
    size_t size;
} DataBuffer;


typedef struct DNSMessage
{
    Header header;
    Question* question_section;
    Record* answer_section;
    Record* authority_section;
    Record* additionnal_section;
} DNSMessage;

unsigned short dualchar_to_unsigned_short(DualChar c) {
    return ((unsigned short)(unsigned char)c.high_char << 8) | (unsigned char)c.low_char;
}


#endif
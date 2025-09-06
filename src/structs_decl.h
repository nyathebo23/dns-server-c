#ifndef STRUCTS_DECL_H
#define STRUCTS_DECL_H

#include <stdbool.h>
#include <stddef.h>

typedef struct Header {
    unsigned short id;
    bool qr;
    char opcode;
    bool aa;    
    bool tc;
    bool rd;    
    bool ra;
    char z;
    char rcode;    
    unsigned short qdcount;
    unsigned short ancount;
    unsigned short nscount;
    unsigned short arcount;
} Header;

typedef struct str {
    char* value;
    size_t length;
} str;

typedef struct Question {
    str qname;
    unsigned short qtype;
    unsigned short qclass;
} Question;

typedef struct Record
{
    str rname;
    unsigned short rtype;
    unsigned short rclass;
    unsigned int ttl;
    unsigned short length;
    char* data;
} Record;

typedef struct DataBuffer {
    const char* buffer;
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


#endif
#ifndef FORWARDING_SERVER_H
#define FORWARDING_SERVER_H

#include "structs_decl.h"

DataBuffer forward_server(char* ip, unsigned short port, char* buffer, int size);
DataBuffer get_answer_section(struct sockaddr_in resolver_addr, int sock, char* header_buff, Question question);


#endif
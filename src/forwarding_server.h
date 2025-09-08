#ifndef FORWARDING_SERVER_H
#define FORWARDING_SERVER_H

#include "structs_decl.h"

data_buffer_t forward_server(struct sockaddr_in resolver_addr, int sock, byte* buffer, int size);
data_buffer_t get_answer_section(struct sockaddr_in resolver_addr, int sock, byte* header_buff, question_t question);


#endif
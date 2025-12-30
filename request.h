#ifndef REQUEST
#define REQUEST

#include <stdio.h>
#include <stdlib.h>

typedef struct response{
    char* content;
    size_t length;
} response;

typedef struct vrr{
    char* METHOD;
    char* ARGS;
    response* rsp;
} vrr;

void ReqSetMethod(vrr* obj, char* method);

void ReqSetArgs(vrr* obj, char* args);

void ReqPerformReq(vrr* obj);





#endif

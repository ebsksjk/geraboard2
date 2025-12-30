#include "../request.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <curl/curl.h>

static size_t write_cb(void *contents, size_t size, size_t nmemb, void *userp) {
    //*contents: response contents, size=1 (?), nmemb: size of contents, userp: pointer to struct to save data
    size_t realsize = size * nmemb; //
    response *mem = (response *)userp; //cast void back to response

    char *ptr = realloc(mem->content, mem->length + realsize + 1); //realloc new * to match response size (+1 for \0)

    mem->content = ptr;
    memcpy(&(mem->content[mem->length]), contents, realsize);
    mem->length += realsize;
    mem->content[mem->length] = 0; //add \0


    return realsize;
}


void ReqSetMethod(vrr* obj, char* method){
    obj->METHOD=method;
}

void ReqSetArgs(vrr* obj, char* args){
    obj->ARGS=args;
}

void ReqPerformReq(vrr* obj){
    CURL *curl;
    CURLcode result;


    result = curl_global_init(CURL_GLOBAL_ALL);

    //printf("trying to malloc... (got %s and %s)\n", obj->METHOD, obj->ARGS);

    response* trsp = malloc(sizeof(response));

    trsp->content = malloc(1); //just to have some memory
    trsp->length = 0;             //there's no data yet
    curl = curl_easy_init();

    printf("trying to sprintf... (got %s and %s)\n", obj->METHOD, obj->ARGS);

    int buflen = 28 + strlen(obj->METHOD) + strlen(obj->ARGS) + 1;
    char* url = calloc(buflen, sizeof(char));

    int len = sprintf(url, "https://www.vrr.de/vrr-efa/%s?%s", obj->METHOD, obj->ARGS);
    printf("total request len: %d (req: %s)\n", len, url);


    if(curl) {

        //set URL
        curl_easy_setopt(curl, CURLOPT_URL, url);
        //set process function
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_cb);
        //set obj to be written into (used as userp*)
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, (void *)trsp);

        //perform curl request
        result = curl_easy_perform(curl);

        /* check for errors */
        if(result != CURLE_OK) {
            fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(result));
        }
        else {
            //response is now in chunk.content
            obj->rsp = trsp;
            //printf("response: %s", obj->rsp->content);
            //printf("%lu bytes retrieved\n", (unsigned long)obj->rsp->length);
        }

        //remove curl object
        curl_easy_cleanup(curl);
    }

    //delete url pointer
    free(url);

    //clear all behind the scenes curl shit
    curl_global_cleanup();
}

/*
   Simple test with libxml2 <http://xmlsoft.org>. It displays the name
   of the root element and the names of all its children (not
   descendents, just children).

   On Debian, compiles with:
   gcc -Wall -o read-xml2 $(xml2-config --cflags) $(xml2-config --libs) \
                    read-xml2.c -lxml2 

*/

#include <stdio.h>
#include <string.h>

#include "request.h"
#include "stopfinder.h"

#define nameof(var) (#var)




int main(int argc, char **argv) {

    STOPFINDER_REQUEST* r = malloc(sizeof(STOPFINDER_REQUEST));

    stpfeasyinit(r);

    stpfsetoption(r, NAME, "Rheinbach%20Bf");

    STOPFINDER_STOP_LIST* rs = stpfperformreq(r);

    printf("calling delete\n");
    free(r);
    free(rs);


 /*

    free(tmp.rsp->content);
    free(tmp.rsp);*/
    return 0;
}

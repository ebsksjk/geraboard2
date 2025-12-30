#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <libxml/parser.h>

#include "../request.h"
#include "../stopfinder.h"

#define nameof(var) (#var)

void print_element_names(xmlNode * a_node)
{
    xmlNode *cur_node = NULL;

    for (cur_node = a_node; cur_node; cur_node = cur_node->next) {
        if (cur_node->type == XML_ELEMENT_NODE) {
            printf("node type: Element, name: %s\n", cur_node->name);
        }

        print_element_names(cur_node->children);
    }
}

STOPFINDER_STOP_LIST* stpfparseres(char* rsp){
    xmlDoc         *document;
    xmlNode        *root;

    document = xmlParseDoc(rsp);
    root = xmlDocGetRootElement(document);

    xmlXPathContextPtr ctxt = xmlXPathNewContext(document);
    xmlXPathObjectPtr result = xmlXPathEvalExpression(ctxt, ".//*/itdOdvName/odvNameElem");


    print_element_names(root);

    /*free the document*/
    xmlXPathFreeObject(result);
    xmlXPathFreeContext(ctxt);
    xmlFreeDoc(document);
}

void stpfeasyinit(STOPFINDER_REQUEST* rq) {
    rq->coordOutputFormat = "WGS84[dd.ddddd]";
    rq->name_sf = "Bonn%20Hbf";
    rq->type_sf = "any";
    rq->doNotSearchForStops_sf = "0";
    rq->version = "10.6.14.22";
    rq->anyObjFilter_sf = "2";
    rq->vrrStopFinderMacro = "1";
    rq->serverInfo = "0";
    rq->locationServerActive = "1";
}

void stpfsetoption(STOPFINDER_REQUEST* rq, STOPFINDER_REQUEST_OPTIONS option, char* value) {
    char** req = (char**) rq;
    req[option] = value;
}

STOPFINDER_STOP_LIST* stpfperformreq(STOPFINDER_REQUEST* rq) {

    char* buff = calloc(2048, sizeof(char));
    char** tmp = (char**)rq;

    sprintf(buff,
        "coordOutputFormat=%s"
        "&name_sf=%s"
        "&type_sf=%s"
        "&doNotSearchForStops_sf=%s"
        "&version=%s"
        "&anyObjFilter_sf=%s"
        "&vrrStopFinderMacro=%s"
        "&serverInfo=%s"
        "&locationServerActive=%s",
        tmp[0],
        tmp[1],
        tmp[2],
        tmp[3],
        tmp[4],
        tmp[5],
        tmp[6],
        tmp[7],
        tmp[8]
    );

    vrr* req = malloc(sizeof(vrr));
    ReqSetMethod(req, "XML_STOPFINDER_REQUEST");
    ReqSetArgs(req, buff);



    ReqPerformReq(req);

    printf("got response:\n%s\nwith len %lu\n", req->rsp->content, (unsigned long)req->rsp->length);

    stpfparseres(req->rsp->content);

    free(buff);
    free(req->rsp->content);
    free(req->rsp);
    free(req);

    STOPFINDER_STOP_LIST* res = malloc(sizeof(STOPFINDER_STOP_LIST));

    return res;
}






#ifndef STOPFINDER
#define STOPFINDER

#include <stdio.h>
#include <stdlib.h>

#include "request.h"

typedef enum STOPFINDER_REQUEST_OPTIONS {
    COORDOUTPUTFORMAT = 0,
    NAME,
    TYPE,
    DONOTSEARCHFORSTOPS,
    VERSION,
    ANYOBJFILTER,
    VRRSTOPFINDERMACRO,
    SERVERINFO,
    locationServerActive,
    STPRO_LAST
} STOPFINDER_REQUEST_OPTIONS;

typedef struct STOPFINDER_REQUEST {
    char* coordOutputFormat;
    char* name_sf;
    char* type_sf;
    char* doNotSearchForStops_sf;
    char* version;
    char* anyObjFilter_sf;
    char* vrrStopFinderMacro;
    char* serverInfo;
    char* locationServerActive;
} STOPFINDER_REQUEST;

typedef struct STOPFINDER_RESPONSE {
    int match_quality;
    float x;
    float y;
    char* mapName;
    char* id;
    char* omc;
    char* placeID;
    char* anyType;
    char* anyTypeSort;
    char* locality;
    char* objectName;
    char* buildingName;
    char* buildingNumber;
    char* postCode;
    char* streetName;
    char* nameKey;
    char* mainLocality;
    char* stateless;
    char* gid;
    char* tariffArea;
    char* tariffAreaName;
    char* tariffLayer1;
    char* tariffLayer2;
    char* value;
    char* friendlyName;
} STOPFINDER_RESPONSE;

typedef struct STOPFINDER_STOP_LIST {
    STOPFINDER_RESPONSE** stops;
    size_t count;

} STOPFINDER_STOP_LIST;

void stpfeasyinit(STOPFINDER_REQUEST* rq);

void stpfsetoption(STOPFINDER_REQUEST* rq, STOPFINDER_REQUEST_OPTIONS option, char* value);

STOPFINDER_STOP_LIST* stpfperformreq(STOPFINDER_REQUEST* rq);

#endif

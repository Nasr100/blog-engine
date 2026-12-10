#ifndef RESPONSEMSG_SERIALIZATION

#define  RESPONSEMSG_SERIALIZATION

#include "../../shared/utils/helpers.h"
#include "../../shared/libs/cJSON.h"


cJSON* responseMsg_to_json(int success,char* message);
char* responseMsgCjson_to_string(cJSON* responseMsg) ;



#endif
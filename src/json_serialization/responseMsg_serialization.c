#include <stdlib.h>  // for malloc, free
#include <string.h>
#include "../include/responseMsg_serialization.h" 

cJSON* responseMsg_to_json(int success,char* message){
     cJSON* json = cJSON_CreateObject();
     if(success){
          cJSON_AddStringToObject(json, "success", "true");
     }else{
          cJSON_AddStringToObject(json, "success", "false");
     }
     cJSON_AddStringToObject(json, "Message", message);//error risk if msg->msg is not string
     return json;


}


char* responseMsgCjson_to_string(cJSON* responseMsg) {
    char* json_str = cJSON_Print(responseMsg);
    return json_str;
}

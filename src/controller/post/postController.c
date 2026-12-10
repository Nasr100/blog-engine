#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "postController.h"
#include "../../../shared/utils/helpers.h"
#include "../../service/post/postService.h"
#include "../../include/post_serializer.h"
#include "../../include/response_builder.h"
#include "../../include/request_parser.h"
#include "../../include/responseMsg_serialization.h" 
#include "../../../shared/utils/file_utils.h"

int get_postbyId_json(int socket, http_message* message,AppContext* ctx){
    puts("===================================ENTERING POST BY ID CONTROLLER===================================");
    cJSON* responseMsgJson;
    repsonseMsg* rm;
    char* jsonString ;
    char* str_id = get_last_uri(message->request->request_uri);
    int id = atoi(str_id);
    if(id == 0){
        char* err = "post id needs to be an integer";
        rm = create_response(0,err,400,NULL);

        //serialisation
        responseMsgJson = responseMsg_to_json(rm->success,rm->msg);
        jsonString = responseMsgCjson_to_string(responseMsgJson);
        //sending response
        send_response(rm->code_status,JSON,strlen(jsonString),socket,jsonString);
        //destroying
         destroy_responseMsg(rm);
         cJSON_Delete(responseMsgJson);
         free(jsonString);
        return -1;
    }
    rm = postService_get_postById(ctx->postService,id);
    post* p = (post*)rm->data;//casting data to post object
    if(p == NULL){
        responseMsgJson = responseMsg_to_json(rm->success,rm->msg);
        jsonString = responseMsgCjson_to_string(responseMsgJson);
        send_response(rm->code_status,JSON,strlen(jsonString),socket,jsonString);
        destroy_responseMsg(rm);
         cJSON_Delete(responseMsgJson);
         free(jsonString);
        return -1;
    }
    //getting the blog from the path
    size_t fileSize;
    char* blogText = read_file(p->path,&fileSize);

    //creating JSON object
    cJSON* post_json = post_to_json((post*)rm->data,blogText);
    responseMsgJson = responseMsg_to_json(rm->success,rm->msg);
    cJSON_AddItemToObject(responseMsgJson,"data",post_json);
    jsonString = cJSON_Print(responseMsgJson);
    send_response(rm->code_status,JSON,strlen(jsonString),socket, jsonString);
    free(jsonString);
    cJSON_Delete(responseMsgJson);
    destroy_post((post*)rm->data);
    destroy_responseMsg(rm);

    //free the blogText
    free(blogText);
    return 0;
}

// int get_postbyId_html(int socket,http_message* message,AppContext* ctx){
//      char* str_id = get_last_uri(message->request->request_uri);
//     int id = atoi(str_id);
//     if(id == 0){
//         //send 404 page
        
//         // send_json_response(socket, "{\"error\":\"post id need to be an integer\"}", 400);
//         return -1;
//     }
//     repsonseMsg* rm = postService_get_postById(ctx->postService,id);
    
//     if(rm->data == NULL){
//         //send 404 page
//     }
//     post* p = rm->data;
//     //convert to html
//     return 0;
// }

// int postController_get_AllpostsPreview(int socket, http_message* message, AppContext* ctx){
//     (void)message;
//     puts("IM ENTERING GET POSTS API..");
//     repsonseMsg* rm = postService_get_allPostsPreview(ctx->postService);
    
//     if(rm->data == NULL){
//         // send_json_response(socket, rm->err_msg, rm->code_status);
//         destroy_responseMsg(rm);
//         return -1;
//     }
    
//     dynamic_array* posts = (dynamic_array*)rm->data;
    
//     // 🎯 Create proper JSON structure
//     cJSON* root = cJSON_CreateObject();
//     cJSON* posts_array = cJSON_CreateArray();
    
//     // // Add each post to the array
//     for(int i = 0; i < posts->count; i++){
//         post* p = posts->array[i];
//         cJSON* post_json = post_to_json(p);
//         cJSON_AddItemToArray(posts_array, post_json);
//     }
    
//     // // 🎯 Add the array to the root object
//     cJSON_AddItemToObject(root, "posts", posts_array);
//     cJSON_AddNumberToObject(root, "count", posts->count);
    
//     char* json_str = cJSON_Print(root);
    
//     // send_json_response(socket, json_str, 200);
    
//     // Cleanup
//     free(json_str);
//     cJSON_Delete(root);
    
//     for(int i = 0; i < posts->count; i++){
//         post* p = posts->array[i];
//         destroy_post(p);
//     }
//     dynamic_array_destroy(posts);
//     destroy_responseMsg(rm);
//     return 0;
// }
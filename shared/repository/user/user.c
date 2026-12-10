#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "user.h"
#include "../../utils/helpers.h"
// #include <openssl/evp.h>

user* create_user(int id,char* email,char*firstname,char* lastname,char* password,char* username,int age,char* sex,int is_deleted,int is_admin){
    user* u= malloc(sizeof(user));
    if(u==NULL)return NULL;
    u->email = my_strdup(email);
    u->password= my_strdup(password);
    u->firstname= my_strdup(firstname);
    u->lastname= my_strdup(lastname);
    u->sex = sex[0];
    u->username = my_strdup(username);
    u->age = age;
    u->user_id = id;
    u->is_deleted = is_deleted;
    u->is_admin = is_admin;
    return u;
}

void destroy_user(user* user){
    if(user==NULL)return ;
    if(user->email)free(user->email);
    user->email = NULL;
    if(user->password)free(user->password);
    user->password = NULL;
    if(user->username)free(user->username);
    user->username = NULL;
    if(user->firstname)free(user->firstname);
    user->firstname = NULL;
    if(user->lastname)free(user->lastname);
    user->lastname = NULL;
    free(user);
}
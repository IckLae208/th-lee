#ifndef MODELS_H
#define MODELS_H
#include <time.h>
#include "config.h"
typedef struct { int id; char name[NAME_LEN]; char login_id[ID_LEN]; char password[PW_LEN]; } User;
typedef struct {
 int id, author_id, zone;
 char category[30], title[TITLE_LEN], content[CONTENT_LEN];
 int returned, deleted;
 time_t created_at;
} Post;
#endif

#ifndef USER_H
#define USER_H
#include "models.h"
void users_load(void); void users_save(void);
int user_register(void); int user_login(void); int user_switch(void);
User *user_find(int id); User *user_current(void);
#endif

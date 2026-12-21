#ifndef CONFIG_H
#define CONFIG_H
#define MAX_USERS 100
#define MAX_POSTS 500
#define MAX_POSTS_PER_ZONE 50
#define TITLE_LEN 100
#define CONTENT_LEN 500
#define NAME_LEN 30
#define ID_LEN 30
#define PW_LEN 30
#define ZONE_COUNT 4
#define USER_FILE "users.dat"
#define POST_FILE "posts.dat"
extern const char *ZONES[ZONE_COUNT];
#endif

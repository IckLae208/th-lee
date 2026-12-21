#include <stdio.h>
#include <string.h>
#include "user.h"
#include "io.h"
static User users[MAX_USERS]; static int count=0, current_id=-1, next_id=1;
void users_load(void) {
 FILE *f=fopen(USER_FILE,"rb"); if(!f)return;
 count=(int)fread(users,sizeof(User),MAX_USERS,f); fclose(f);
 for(int i=0;i<count;i++) if(users[i].id>=next_id) next_id=users[i].id+1;
}
void users_save(void) {
 FILE *f=fopen(USER_FILE,"wb"); if(!f){puts("사용자 저장 실패");return;}
 fwrite(users,sizeof(User),count,f); fclose(f);
}
User *user_find(int id) { for(int i=0;i<count;i++) if(users[i].id==id)return &users[i]; return NULL; }
User *user_current(void) { return user_find(current_id); }
int user_register(void) {
 if(count>=MAX_USERS){puts("계정 저장 공간이 가득 찼습니다.");return 0;}
 User u={0}; read_line("이름: ",u.name,sizeof(u.name));
 read_line("아이디: ",u.login_id,sizeof(u.login_id));
 read_line("비밀번호: ",u.password,sizeof(u.password));
 if(!u.name[0]||!u.login_id[0]||!u.password[0]){puts("모든 항목을 입력하세요.");return 0;}
 for(int i=0;i<count;i++) if(!strcmp(users[i].login_id,u.login_id)){puts("이미 사용 중인 아이디입니다.");return 0;}
 u.id=next_id++; users[count++]=u; users_save(); puts("회원가입이 완료되었습니다."); return 1;
}
int user_login(void) {
 char id[ID_LEN],pw[PW_LEN]; read_line("아이디: ",id,sizeof(id)); read_line("비밀번호: ",pw,sizeof(pw));
 for(int i=0;i<count;i++) if(!strcmp(users[i].login_id,id)&&!strcmp(users[i].password,pw)){
 current_id=users[i].id; printf("%s님 로그인되었습니다.\n",users[i].name); return 1; }
 puts("아이디 또는 비밀번호가 올바르지 않습니다."); return 0;
}
int user_switch(void) { current_id=-1; puts("새 계정으로 로그인합니다."); return user_login(); }

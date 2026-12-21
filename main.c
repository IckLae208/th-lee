#include <stdio.h>
#ifdef _WIN32
#include <windows.h>
#endif
#include "user.h"
#include "post.h"
#include "io.h"
int main(void){
#ifdef _WIN32
 SetConsoleOutputCP(CP_UTF8);
 SetConsoleCP(CP_UTF8);
#endif
 users_load();posts_load();puts("부산대 캠퍼스 분실물 게시판");
 for(;;){
  if(!user_current()){
   puts("\n1. 로그인  2. 회원가입  0. 종료");int a=read_int("선택: ",0,2);
   if(a==0) break;
   if(a==1) user_login();
   else user_register();
   continue;
  }
  User *u=user_current();
  printf("\n=== 메인 메뉴 | 로그인: %s ===\n",u->name);
  puts("1. 장소별 게시판 조회\n2. 분실물 글 작성\n3. 내 등록 글 관리\n4. 게시글 검색\n5. 계정 전환\n0. 종료");
  int c=read_int("선택: ",0,5);
  switch(c){case 1:board_menu();break;case 2:post_create();break;case 3:my_posts_menu();break;case 4:search_posts();break;case 5:user_switch();break;case 0:users_save();posts_save();puts("종료합니다.");return 0;}
 }
 users_save();posts_save();puts("종료합니다.");return 0;
}

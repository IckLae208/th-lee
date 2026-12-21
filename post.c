#include <stdio.h>
#include <string.h>
#include <time.h>
#include "post.h"
#include "user.h"
#include "io.h"
const char *ZONES[ZONE_COUNT]={"동쪽 구역","서쪽 구역","남쪽 구역","북쪽 구역"};
static const char *CATS[]={"전자기기","지갑·카드","의류·가방","문구류","기타"};
#define CAT_COUNT 5
static Post posts[MAX_POSTS]; static int count=0,next_id=1;
void posts_load(void) {
 FILE *f=fopen(POST_FILE,"rb"); if(!f)return;
 count=(int)fread(posts,sizeof(Post),MAX_POSTS,f); fclose(f);
 for(int i=0;i<count;i++) if(posts[i].id>=next_id)next_id=posts[i].id+1;
}
void posts_save(void) { FILE *f=fopen(POST_FILE,"wb"); if(!f){puts("게시글 저장 실패");return;} fwrite(posts,sizeof(Post),count,f); fclose(f); }
static int active_count(int z){int n=0;for(int i=0;i<count;i++)if(!posts[i].deleted&&posts[i].zone==z)n++;return n;}
static int find_post(int id){for(int i=0;i<count;i++)if(posts[i].id==id&&!posts[i].deleted)return i;return -1;}
static int zone_choice(void){puts("\n발견 장소 - 부산대학교 캠퍼스 방향 선택");for(int i=0;i<ZONE_COUNT;i++)printf("%d. %s\n",i+1,ZONES[i]);return read_int("선택: ",1,ZONE_COUNT)-1;}
static int cat_choice(void){puts("\n분실물 종류");for(int i=0;i<CAT_COUNT;i++)printf("%d. %s\n",i+1,CATS[i]);return read_int("선택: ",1,CAT_COUNT)-1;}
static void sort_newest(int a[],int n){for(int i=0;i<n-1;i++)for(int j=i+1;j<n;j++)if(posts[a[i]].created_at<posts[a[j]].created_at){int t=a[i];a[i]=a[j];a[j]=t;}}
static void show_post(Post *p){
 User *u=user_find(p->author_id); char dt[32]="시간 정보 없음"; struct tm *tmv=localtime(&p->created_at);
 if(tmv)strftime(dt,sizeof(dt),"%Y-%m-%d %H:%M",tmv);
 printf("\n[%d] %s | %s | %s\n제목: %s\n내용: %s\n작성자: %s | %s | %s\n",
 p->id,ZONES[p->zone],p->category,p->returned?"반환 완료":"반환 대기",p->title,p->content,u?u->name:"알 수 없음",dt,p->returned?"완료":"미완료");
}
static void auto_remove_oldest(int z){
 int old=-1;for(int i=0;i<count;i++)if(!posts[i].deleted&&posts[i].zone==z&&(old<0||posts[i].created_at<posts[old].created_at))old=i;
 if(old>=0){posts[old].deleted=1;printf("게시글 한도 초과: 오래된 글 %d번을 자동 제거했습니다.\n",posts[old].id);}
}
void board_menu(void){
 int z=zone_choice(),a[MAX_POSTS],n=0;for(int i=0;i<count;i++)if(!posts[i].deleted&&posts[i].zone==z)a[n++]=i;
 sort_newest(a,n);printf("\n=== %s 게시판 ===\n",ZONES[z]);if(!n)puts("등록된 글이 없습니다.");
 for(int i=0;i<n;i++) show_post(&posts[a[i]]);
 pause_enter();
}
void post_create(void){
 User *me=user_current();if(!me)return;if(count>=MAX_POSTS){puts("전체 게시글 저장 공간이 가득 찼습니다.");return;}
 Post p={0};p.zone=zone_choice();strcpy(p.category,CATS[cat_choice()]);
 read_line("제목: ",p.title,sizeof(p.title));read_line("내용: ",p.content,sizeof(p.content));
 if(!p.title[0]||!p.content[0]){puts("제목과 내용을 입력해야 합니다.");return;}
 if(active_count(p.zone)>=MAX_POSTS_PER_ZONE)auto_remove_oldest(p.zone);
 p.id=next_id++;p.author_id=me->id;p.created_at=time(NULL);posts[count++]=p;posts_save();
 printf("%d번 글이 등록되었습니다.\n",p.id);
}
void my_posts_menu(void){
 User *me=user_current();if(!me)return;int a[MAX_POSTS],n=0;
 for(int i=0;i<count;i++)if(!posts[i].deleted&&posts[i].author_id==me->id)a[n++]=i;
 sort_newest(a,n);puts("\n내 등록 글");if(!n){puts("작성한 글이 없습니다.");pause_enter();return;}
 for(int i=0;i<n;i++)show_post(&posts[a[i]]);
 int id=read_int("관리할 글 번호 (0: 취소): ",0,1000000);if(!id)return;
 int k=find_post(id);if(k<0||posts[k].author_id!=me->id){puts("글이 없거나 본인 글이 아닙니다.");pause_enter();return;}
 puts("1. 수정  2. 반환 상태 변경  3. 삭제  0. 취소");int c=read_int("선택: ",0,3);
 if(c==1){read_line("새 제목: ",posts[k].title,sizeof(posts[k].title));read_line("새 내용: ",posts[k].content,sizeof(posts[k].content));if(!posts[k].title[0]||!posts[k].content[0])puts("빈 제목/내용은 허용되지 않습니다.");else puts("수정했습니다.");}
 if(c==2){posts[k].returned=!posts[k].returned;puts(posts[k].returned?"반환 완료로 변경했습니다.":"반환 대기로 변경했습니다.");}
 if(c==3){posts[k].deleted=1;puts("삭제했습니다.");}
 posts_save();pause_enter();
}
void search_posts(void){
 int mode=read_int("1. 키워드 검색  2. 카테고리 검색: ",1,2),cat=-1;char key[100]="";
 if(mode==1)read_line("검색어(제목/내용): ",key,sizeof(key));else cat=cat_choice();
 int a[MAX_POSTS],n=0;
 for(int i=0;i<count;i++){if(posts[i].deleted)continue;int ok=0;
 if(mode==2)ok=!strcmp(posts[i].category,CATS[cat]);
 else ok=strstr(posts[i].title,key)!=NULL||strstr(posts[i].content,key)!=NULL;
 if(ok)a[n++]=i;
 }
 sort_newest(a,n);printf("\n검색 결과 %d건\n",n);for(int i=0;i<n;i++)show_post(&posts[a[i]]);
 if(!n) puts("검색 결과가 없습니다.");
 pause_enter();
}

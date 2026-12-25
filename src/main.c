#include "hostelops.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
static void seed_demo(Store *s){
 store_add_room(s,101,"A",2); store_add_room(s,102,"A",2); store_add_room(s,201,"B",3);
 store_add_student(s,1001,"Aarav Sharma","CSE",1,18000); store_add_student(s,1002,"Meera Nair","ECE",1,18000);
 store_add_student(s,1003,"Kabir Singh","ME",2,17500); store_add_student(s,1004,"Ananya Rao","CSE",1,18000);
 store_allocate_room(s,1001,101); store_allocate_room(s,1002,101); store_allocate_room(s,1003,201); store_allocate_room(s,1004,102);
 store_pay_mess(s,1001,18000); store_pay_mess(s,1002,9000); store_pay_mess(s,1004,18000);
 int id; store_add_complaint(s,1002,"Water",5,"No water in washroom",12,&id);
 store_add_complaint(s,1003,"WiFi",3,"Slow WiFi on second floor",11,&id);
 store_add_complaint(s,1001,"Mess",2,"Request Jain food counter",10,&id);
}
static void print_help(void){ printf("HostelOps - Smart Hostel Management System (C)\nUsage:\n  ./hostelops --demo\n  ./hostelops --data data/sample.csv\n  ./hostelops            interactive menu\n"); }
static int read_int(const char *prompt){ char buf[64]; printf("%s",prompt); if(!fgets(buf,sizeof buf,stdin)) return -1; return atoi(buf); }
static void interactive(Store *s){
 for(;;){ printf("\n1 Summary  2 Students  3 Rooms  4 Complaints  5 Next priority ticket  6 Pay mess  7 Resolve ticket  0 Exit\n"); int ch=read_int("Choice: "); if(ch==0) break;
  else if(ch==1) report_summary(s); else if(ch==2) report_students(s); else if(ch==3) report_rooms(s); else if(ch==4) report_complaints(s);
  else if(ch==5){ Complaint *c=store_next_priority_complaint(s); if(c) printf("Handle ticket #%d (priority %d): %s\n",c->id,c->priority,c->title); else printf("No open tickets.\n"); }
  else if(ch==6){ int id=read_int("Student ID: "); int amt=read_int("Amount Rs: "); printf("%s\n",ho_status_str(store_pay_mess(s,id,amt))); }
  else if(ch==7){ int id=read_int("Ticket ID: "); printf("%s\n",ho_status_str(store_resolve_complaint(s,id))); }
  else printf("Invalid choice.\n"); }
}
int main(int argc,char **argv){ Store s; store_init(&s);
 if(argc>1 && strcmp(argv[1],"--help")==0){ print_help(); store_free(&s); return 0; }
 if(argc>2 && strcmp(argv[1],"--data")==0){ HoStatus st=store_load_csv(&s,argv[2]); if(st!=HO_OK){ fprintf(stderr,"Load failed: %s\n",ho_status_str(st)); store_free(&s); return 1; } report_summary(&s); report_students(&s); report_rooms(&s); report_complaints(&s); Complaint *c=store_next_priority_complaint(&s); if(c) printf("\nNext priority ticket: #%d %s\n",c->id,c->title); }
 else if(argc>1 && strcmp(argv[1],"--demo")==0){ seed_demo(&s); report_summary(&s); report_students(&s); report_rooms(&s); report_complaints(&s); Complaint *c=store_next_priority_complaint(&s); if(c) printf("\nNext priority ticket: #%d %s\n",c->id,c->title); }
 else { seed_demo(&s); interactive(&s); }
 store_free(&s); return 0; }

#include "hostelops.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void){ Store s; store_init(&s);
 assert(store_add_room(&s,101,"A",1)==HO_OK);
 assert(store_add_room(&s,101,"A",1)==HO_ERR_DUPLICATE);
 assert(store_add_room(&s,102,"A",0)==HO_ERR_INVALID);
 assert(store_add_student(&s,1,"Aarav","CSE",1,1000)==HO_OK);
 assert(store_add_student(&s,2,"Meera","ECE",1,1000)==HO_OK);
 assert(store_add_student(&s,2,"Dup","ECE",1,1)==HO_ERR_DUPLICATE);
 assert(store_allocate_room(&s,1,101)==HO_OK);
 assert(store_allocate_room(&s,2,101)==HO_ERR_FULL);
 assert(store_pay_mess(&s,1,400)==HO_OK);
 assert(store_total_outstanding(&s)==1600);
 int a,b; assert(store_add_complaint(&s,1,"Water",5,"No water",3,&a)==HO_OK);
 assert(store_add_complaint(&s,2,"WiFi",3,"Slow",1,&b)==HO_OK);
 assert(store_next_priority_complaint(&s)->id==a);
 assert(store_resolve_complaint(&s,a)==HO_OK);
 assert(store_next_priority_complaint(&s)->id==b);
 assert(store_binary_search_student(&s,2)!=NULL);
 assert(store_binary_search_student(&s,99)==NULL);
 store_sort_students_by_name(&s); assert(strcmp(s.students[0].name,"Aarav")==0);
 assert(store_save_csv(&s,"build/test_roundtrip.csv")==HO_OK);
 Store t; store_init(&t); assert(store_load_csv(&t,"build/test_roundtrip.csv")==HO_OK);
 assert(t.student_count==2 && t.room_count==1 && t.complaint_count==2);
 assert(store_total_outstanding(&t)==1600);
 store_free(&t); store_free(&s);
 printf("All HostelOps tests passed.\n"); return 0; }

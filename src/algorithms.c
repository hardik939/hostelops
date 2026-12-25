#include "hostelops.h"
#include <stdlib.h>
#include <string.h>
/* Sorting/searching module: deliberately separate so learners can compare
   qsort comparators, binary search, and priority selection in one place. */
static int cmp_name(const void *a,const void *b){ return strcmp(((const Student*)a)->name,((const Student*)b)->name); }
static int cmp_id(const void *a,const void *b){ int x=((const Student*)a)->id,y=((const Student*)b)->id; return (x>y)-(x<y); }
static int cmp_dues(const void *a,const void *b){ const Student *x=a,*y=b; long dx=x->mess_due-x->mess_paid, dy=y->mess_due-y->mess_paid; return (dy>dx)-(dy<dx); }
void store_sort_students_by_name(Store *s){ qsort(s->students,s->student_count,sizeof(Student),cmp_name); }
void store_sort_students_by_dues_desc(Store *s){ qsort(s->students,s->student_count,sizeof(Student),cmp_dues); }
Student *store_binary_search_student(Store *s,int id){ qsort(s->students,s->student_count,sizeof(Student),cmp_id); size_t lo=0,hi=s->student_count; while(lo<hi){ size_t mid=lo+(hi-lo)/2; if(s->students[mid].id==id) return &s->students[mid]; if(s->students[mid].id<id) lo=mid+1; else hi=mid; } return NULL; }
Complaint *store_next_priority_complaint(Store *s){ Complaint *best=NULL; for(size_t i=0;i<s->complaint_count;i++){ Complaint *c=&s->complaints[i]; if(c->status==HO_RESOLVED) continue; if(!best||c->priority>best->priority||(c->priority==best->priority&&c->created_day<best->created_day)) best=c; } return best; }
